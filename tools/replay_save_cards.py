"""Compare verified memory card writes from two native processes."""
from datetime import datetime
import hashlib


def checked(condition, message):
    if not condition:
        raise ValueError(message)


def save_clock(data):
    # The Windows writer uses GetLocalTime and exports six BCD calendar fields.
    status, second, minute, hour, pad, day, month, year = data[0x12:0x1A]
    fields = (year, month, day, hour, minute, second)
    checked(status == pad == 0 and all((v >> 4) < 10 and (v & 15) < 10 for v in fields),
            "invalid Windows save clock")
    y, m, d, h, mi, s = [(v >> 4) * 10 + (v & 15) for v in fields]
    try:
        return datetime(2000 + y, m, d, h, mi, s).isoformat()
    except ValueError as error:
        raise ValueError("invalid Windows save clock") from error


def compare_slot_writes(reference, observed, reference_dir, observed_dir):
    """Both write receipts have already passed the original record checksum validation."""
    record = reference["record"]
    cpu_hash = reference["profile_after"][record]
    device_hash = observed["profile_after"].get(record)
    expected_manifest = dict(reference["profile_after"])
    expected_manifest[record] = device_hash
    checked(observed == dict(reference, profile_after=expected_manifest, checksum=observed["checksum"]),
            "device slot write differs from the CPU write")
    a = (reference_dir / record).read_bytes()
    b = (observed_dir / record).read_bytes()
    checked(hashlib.sha256(a).hexdigest() == cpu_hash and hashlib.sha256(b).hexdigest() == device_hash,
            "saved record changed during comparison")
    if a == b:
        return {"byte_identical": True}
    # Both clocks have zero status/padding. The checksum was verified on each
    # original record. Every other header, payload and padding byte must match.
    checked(a[:0x12] == b[:0x12] and a[0x1A:0xB110] == b[0x1A:0xB110] and a[0xB118:] == b[0xB118:],
            "device slot write differs outside the Windows save clock and checksum")
    return {"byte_identical": False, "cpu_local_time": save_clock(a), "device_local_time": save_clock(b)}
