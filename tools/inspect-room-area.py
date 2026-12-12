"""Read an authored SCA area by ID, never by enemy/model kind or record index."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import re
import struct

from inspect_assets import bounds, bundle_bounds


def integer(text):
    return int(text, 0)


def room_number(text):
    return int(text[1:], 16) if text[:1].lower() == 'r' else integer(text)


def f32(value):
    try:
        value = struct.unpack('<f', struct.pack('<f', value))[0]
    except OverflowError as error:
        raise ValueError('binary32 overflow in area calculation') from error
    if not math.isfinite(value):
        raise ValueError('nonfinite binary32 area value')
    return value


def contains(vertices, floor, height, point):
    """Original 1F83E8/quad operation order, rounded after each binary32 op."""
    x, y, z = map(f32, point)
    sub = lambda a, b: f32(a-b)
    mul = lambda a, b: f32(a*b)
    ax, az = vertices[0]
    dx, dz = sub(x, ax), sub(z, az)
    bx, bz = sub(vertices[1][0], ax), sub(vertices[1][1], az)
    cx, cz = sub(vertices[2][0], ax), sub(vertices[2][1], az)
    ex, ez = sub(vertices[3][0], ax), sub(vertices[3][1], az)
    horizontal = (mul(bx, dz) <= mul(bz, dx) and mul(ez, dx) <= mul(ex, dz)
                  and mul(sub(bz, cz), sub(dx, cx)) <= mul(sub(bx, cx), sub(dz, cz))
                  and mul(sub(ex, cx), sub(dz, cz)) <= mul(sub(ez, cz), sub(dx, cx)))
    vertical = floor <= y <= f32(floor+height)
    return dict(xyz_binary32=[x, y, z], horizontal_inside=horizontal,
                height_inside=vertical, geometric_inside=horizontal and vertical)


def inspect(iso, asset_index, room, area_id, point=None):
    if type(room) is not int or not 0 <= room <= 0xffff:
        raise ValueError('room must be an unsigned 16-bit number')
    if type(area_id) is not int or not 0 <= area_id <= 0xffff:
        raise ValueError('area ID must be an unsigned 16-bit number, not a record index')
    if point is not None:
        if len(point) != 3:
            raise ValueError('point requires XYZ')
        point = list(map(f32, point))
    relative = f'st{room >> 8:x}/r{room:03x}.dat'
    index = json.loads(Path(asset_index).read_bytes())
    matches = [row for row in index['entries'] if row['path'] == relative]
    if len(matches) != 1:
        raise ValueError('room asset index entry must be unique')
    entry = matches[0]
    offset, size, expected = entry['iso_offset'], entry['size'], entry['sha256']
    if (type(offset) is not int or type(size) is not int or offset < 0 or size < 4
            or not isinstance(expected, str) or not re.fullmatch('[0-9a-f]{64}', expected)):
        raise ValueError('invalid indexed room extent or SHA256')
    with Path(iso).open('rb') as stream:
        bounds(offset, size, stream.seek(0, 2))
        stream.seek(offset)
        raw = stream.read(size)
    if len(raw) != size or hashlib.sha256(raw).hexdigest() != expected:
        raise ValueError('room bytes differ from indexed SHA256')
    start, end = bundle_bounds(raw, 'SCA')
    # Duplicate SCA directories are ambiguous to this static inspection tool.
    count = struct.unpack_from('<I', raw)[0]
    tags = [raw[4+4*count+4*i:8+4*count+4*i].split(b'\0')[0] for i in range(count)]
    if tags.count(b'SCA') != 1:
        raise ValueError('expected exactly one SCA directory')
    bounds(start, 16, end)
    version, records = struct.unpack_from('<HH', raw, start+4)
    if version != 0x100:
        raise ValueError('unsupported SCA version')
    bounds(start+16, records*0x9c, end)
    found = []
    for record_index in range(records):
        at = start+16+record_index*0x9c
        if struct.unpack_from('<H', raw, at+0x36)[0] == area_id:
            found.append((record_index, at))
    if len(found) != 1:
        raise ValueError(f'SCA area ID {area_id:#x}: expected one record, found {len(found)}')
    record_index, at = found[0]
    shape = raw[at+5]
    result = dict(schema=1, room=f'R{room:03X}', asset=relative, room_sha256=expected,
                  namespace='SCA area ID from unit+0x36; not enemy dependency/model kind',
                  area_id=area_id, record_index=record_index, unit_kind=raw[at+0x35], shape=shape,
                  source=dict(room_iso_offset=offset, sca_room_offset=start, unit_room_offset=at,
                              unit_iso_offset=offset+at, id_field_offset=0x36),
                  scope='authored geometry only; runtime enable, facing, collision and gate conditions are not evaluated')
    if shape != 1:
        result.update(geometry=None, diagnostic=f'unsupported shape {shape}; no center or containment inferred')
        if point is not None:
            result['point_relation'] = None
        return result
    floor, height = struct.unpack_from('<2f', raw, at+8)
    values = struct.unpack_from('<8f', raw, at+0x14)
    if not all(map(math.isfinite, (floor, height, *values))):
        raise ValueError('nonfinite shape1 geometry')
    vertices = [list(values[i:i+2]) for i in range(0, 8, 2)]
    result['geometry'] = dict(vertices_xz=vertices, floor=floor, height=height,
                              top_binary32=f32(floor+height),
                              vertex_mean_xz=[sum(values[::2])/4, sum(values[1::2])/4])
    if point is not None:
        result['point_relation'] = contains(vertices, floor, height, point)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--iso', type=Path, required=True)
    parser.add_argument('--asset-index', type=Path, required=True)
    parser.add_argument('--room', type=room_number, required=True, help='e.g. R102 or 0x102')
    parser.add_argument('--area-id', type=integer, required=True, help='unit+0x36 ID, e.g. 0x0f')
    parser.add_argument('--point', type=float, nargs=3, metavar=('X', 'Y', 'Z'))
    args = parser.parse_args()
    try:
        print(json.dumps(inspect(args.iso, args.asset_index, args.room, args.area_id, args.point), indent=2, allow_nan=False))
    except (ValueError, KeyError, TypeError, OSError, struct.error) as error:
        parser.exit(1, f'Room area inspection failed: {error}\n')


if __name__ == '__main__':
    main()
