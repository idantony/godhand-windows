"""Bounded read-only native enemy observations; no game state inference."""
import json

def strip_argv(argv):
    result=[];i=0
    while i<len(argv):
        if argv[i]=='--observe-enemies':
            if i+2>=len(argv):raise ValueError('incomplete inherited enemy observation option')
            i+=3
        else:result.append(argv[i]);i+=1
    return result

def prepare(request,limit,command):
    if request is None:return None
    if len(request)!=2 or any(type(x) is not int for x in request):raise ValueError('enemy observation needs two integer ticks')
    first,last=request
    if not 1<=first<=last<=limit or last>=2**64:raise ValueError('enemy observation outside replay tick limit')
    command.extend(['--observe-enemies',str(first),str(last)])
    return {'first_tick':first,'last_tick':last,'sampling':'post-tick read-only host roster'}

def verify(path,request,terminal_tick):
    if request is None:return {}
    first,last=request['first_tick'],request['last_tick'];end=min(last,terminal_tick)
    pending=[];ticks=[];total=0;zero_epoch_ticks=[]
    def number(value,bits):
        if type(value) is not int or not 0<=value<2**bits:raise ValueError('invalid enemy observation integer')
    for line in path.read_text().splitlines():
        if line.startswith('NATIVE_ENEMY_STATE '):
            row=json.loads(line.split(' ',1)[1]);pending.append(row)
            for name in ('tick','room_epoch'):number(row[name],64)
            for name in ('room','handle','kind','dependency','stamp','hp','yaw_bits','actor_flags','cooldown_bits'):number(row[name],32)
            for name,size in [('state',3),('position_bits',3)]:
                if len(row[name])!=size:raise ValueError('invalid enemy observation vector')
                for x in row[name]:number(x,8 if name=='state' else 32)
        elif line.startswith('NATIVE_ENEMY_ROSTER '):
            row=json.loads(line.split(' ',1)[1]);tick=row['tick']
            for name in ('tick','room_epoch','count'):number(row[name],64)
            for name in ('room','status','player_yaw_bits'):number(row[name],32)
            if tick!=first+len(ticks) or tick>end or row['status']!=0:raise ValueError('enemy roster window/order/status differs')
            if len(pending)!=row['count']:raise ValueError('enemy roster count differs')
            if any((r['tick'],r['room'],r['room_epoch'])!=(tick,row['room'],row['room_epoch']) for r in pending):raise ValueError('enemy roster identity context differs')
            if len({r['handle'] for r in pending})!=len(pending):raise ValueError('duplicate enemy handle in roster')
            ticks.append(tick);total+=len(pending);pending=[]
            if row['room_epoch']==0:zero_epoch_ticks.append(tick)
    if pending or len(ticks)!=max(0,end-first+1):raise ValueError('missing enemy roster rows')
    return {'enemy_observation':dict(request,status='verified',observed_ticks=len(ticks),enemy_rows=total,
        complete=terminal_tick>=last,first_observed=ticks[0] if ticks else None,last_observed=ticks[-1] if ticks else None,
        zero_room_epoch_ticks=zero_epoch_ticks,nonzero_room_epoch_ticks=len(ticks)-len(zero_epoch_ticks))}
