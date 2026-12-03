"""Offline explanatory projection of existing QA warp provenance, without assets/GPU.

Uses the renderer's six-vertex fan and recorded STQ bits. Coordinates are double
precision explanations, not a GS/D3D raster, clamp/filter/alpha or hardware oracle.
"""
import argparse
import hashlib
import json
import math
import os
from pathlib import Path
import re
import struct

FAN = ((0,1,2),(0,2,3),(0,3,4),(0,4,5))


def require(ok, message):
    if not ok:
        raise ValueError(message)


def word(value, digits):
    require(isinstance(value,str) and re.fullmatch('[0-9a-fA-F]{'+str(digits)+'}',value), 'invalid hex field')
    return int(value,16)


def texture(value):
    raw=word(value,16)
    return dict(tbp0=raw&0x3fff,tbw=(raw>>14)&63,psm=(raw>>20)&63,
                tw=(raw>>26)&15,th=(raw>>30)&15,
                width=1<<((raw>>26)&15),height=1<<((raw>>30)&15))


def project(packet, origin, point):
    vertices=packet.get('vertices')
    require(isinstance(vertices,list) and len(vertices)==6, 'requires the renderer six-vertex fan')
    decoded=[]
    for vertex in vertices:
        xy,bits=vertex.get('xy'),vertex.get('stq_bits')
        require(isinstance(xy,list) and len(xy)==2 and all(type(v) is int for v in xy), 'invalid fixed4 XY')
        require(isinstance(bits,list) and len(bits)==3, 'missing STQ bit patterns')
        stq=[struct.unpack('<f',struct.pack('<I',word(v,8)))[0] for v in bits]
        require(all(math.isfinite(v) for v in stq), 'nonfinite STQ')
        decoded.append([((xy[i]&65535)-origin[i])/16 for i in range(2)]+stq)
    domain=texture(packet['tex0'])
    answer=[]
    for index,indices in enumerate(FAN):
        a,b,c=[decoded[i] for i in indices]
        determinant=(b[1]-c[1])*(a[0]-c[0])+(c[0]-b[0])*(a[1]-c[1])
        if determinant==0:
            continue
        wa=((b[1]-c[1])*(point[0]-c[0])+(c[0]-b[0])*(point[1]-c[1]))/determinant
        wb=((c[1]-a[1])*(point[0]-c[0])+(a[0]-c[0])*(point[1]-c[1]))/determinant
        weights=(wa,wb,1-wa-wb)
        if min(weights)<-1e-10 or max(weights)>1+1e-10:
            continue
        stq=[sum(weights[i]*v[channel] for i,v in enumerate((a,b,c))) for channel in (2,3,4)]
        require(stq[2]!=0, 'zero interpolated Q at covered point')
        answer.append(dict(triangle=index,weights=list(weights),interpolated_stq=stq,
            u_texels=stq[0]/stq[2]*domain['width'],v_texels=stq[1]/stq[2]*domain['height']))
    return dict(destination_xy=list(point),covered_by_fan=bool(answer),samples=answer,
                boundary_scope='all enclosing triangles retained; no hardware top-left coverage claim')


def paired(source, packet):
    require(source.get('scene')==packet.get('scene_serial') and
        all(source.get(k)==packet.get(k) for k in ('slot','serial','pc')), 'source/packet identity mismatch')
    require(source.get('ot_known') is True and type(source.get('ot_rank')) is int and source['ot_rank']>=0,
            'warp ordering-table rank is unknown')
    require(packet.get('stage')=='source_trace', 'not a source-trace packet')
    texture(packet['tex0'])
    return dict(source=source,packet=packet)


def analyze(path, scenes, points, origin):
    require(len(origin)==2 and all(type(n) is int and 0<=n<=65535 for n in origin), 'explicit fixed4 origin required')
    require(points and all(len(p)==2 and all(math.isfinite(v) for v in p) for p in points), 'finite output points required')
    require(scenes and all(type(n) is int and n>=0 for n in scenes), 'nonnegative scenes required')
    digest=hashlib.sha256();pending=None;calls=[];found=set();pairs=0
    with Path(path).open('rb') as stream:
        before=os.fstat(stream.fileno())
        for line in stream:
            digest.update(line)
            if line.startswith(b'QA_WARP_SOURCE '):
                require(pending is None, 'warp source has no matching packet')
                require(line.endswith(b'\n'), 'truncated warp source')
                pending=json.loads(line.split(b' ',1)[1])
            elif line.startswith(b'QA_WARP_BOUNDS '):
                require(line.endswith(b'\n'), 'truncated warp bounds')
                packet=json.loads(line.split(b' ',1)[1])
                if packet.get('stage')!='source_trace':
                    continue
                require(pending is not None, 'warp packet has no matching source')
                entry=paired(pending,packet);pending=None;pairs+=1
                if entry['source']['scene'] in scenes:
                    found.add(entry['source']['scene'])
                    entry['texture']=texture(packet['tex0'])
                    entry['points']=[project(packet,origin,p) for p in points]
                    calls.append(entry)
        after=os.fstat(stream.fileno())
    require(pending is None, 'warp source has no final matching packet')
    require(found==set(scenes), 'requested scene has no paired warp calls')
    fields=('st_dev','st_ino','st_size','st_mtime_ns','st_ctime_ns','st_nlink')
    current=Path(path).stat()
    require(all(getattr(before,k)==getattr(after,k)==getattr(current,k) for k in fields), 'trace changed during analysis')
    return dict(schema=1,trace=str(Path(path).resolve()),trace_sha256=digest.hexdigest(),
        paired_calls_in_trace=pairs,xy_origin_fixed4=list(origin),calls=calls,
        scope='Recorded provenance and double-precision explanatory STQ projection only; no asset reads, hardware execution, pixel equivalence or original-effect correctness claim')


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--trace',type=Path,required=True)
    parser.add_argument('--scene',type=int,action='append',required=True)
    parser.add_argument('--point',type=float,nargs=2,action='append',required=True)
    parser.add_argument('--origin',type=int,nargs=2,required=True,help='explicit native GS XY origin in12.4 units')
    parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args()
    try:
        require(not args.output.exists(), "output already exists")
        result=analyze(args.trace,args.scene,args.point,args.origin)
        with args.output.open('x',encoding='utf-8') as output:
            json.dump(result,output,indent=2,allow_nan=False);output.write('\n')
    except (ValueError,KeyError,TypeError,OSError) as error:
        parser.exit(1,str(error)+'\n')
    print(f"{len(result['calls'])} selected calls; {result['paired_calls_in_trace']} paired; output {args.output}")


if __name__=='__main__':main()
