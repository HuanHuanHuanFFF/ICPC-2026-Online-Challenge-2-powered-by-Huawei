"""A small optional compatibility layer for AL262 and expanded V206+Hall. No dependencies."""
if __package__:
    from .modify import one,modify
else:
    from modify import one,modify
def narrow(s):
    # Remove only telemetry for the original beam and chain. No time-reads or RNG are removed.
    cuts=[
      'll tries=0,legal=0,applied=0;', '++tries;', '++legal;', '++applied;',
      'll arcCalls=0,arcPairs=0,arcWould=0;', '++arcCalls;ll before=scanned;',
      'arcPairs+=scanned-before;arcWould+=count;',
      'll enqueued,promoted,held,cut,records;', '++held;', 'else ++cut;', '++promoted;', '++enqueued;',
      'll chordWins=0,chordReps=0,chordPairs=0;', 'll ropen,rhits,rpairs,rok;',
      '++ropen;', '++chordReps;', '++chordPairs;rpairs+=rescue!=nullptr;', '++rok;',
      'if(rescue&&won)++rhits;', 'll samples=0,refreshed=0;', '++samples;err+=abs(e);', '++refreshed;',
      'll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;', '++scans;', '++trials;', '++joined;',
      'survive+=items;', '++completed;', 'gain+=100.*(exp(bestVal)-exp(old))/(Q+100000*(n-1));',
      'll offered,rewound,won,descended;', '++offered;', '++rewound;',
      'double spent,saved;', '++passes;all+=rad==n;', 'saved+=100.*(exp(bestVal)-exp(old))/(Q+100000.*(n-1));',
      'bool switched=false,armed=false,had=false,waiting=false,contains=false;', 'bool visited=false,pickedBackup=false;',
      'switched=had;armed=waiting;', 'visited=true;', 'had=switched;waiting=armed;switched|=armed;',
      'pickedBackup=visited;contains=switched;if(visited)++Recourse::won;',
    ]
    changes=[
      ('long long chains,steps,imps,scanned;', 'long long chains,steps,scanned;'),
      ('++chordWins;', '{}'), # The condition still runs cross() and both original draws.
      ('double out[N],in[N],err=0;', 'double out[N],in[N];'),
      ('int prior[N][N],blend=1;', 'int prior[N][N];'),
      ('int rounds=7,sequence=0;', 'int rounds=7;'), ('rev=(i+sequence)&1;', 'rev=i&1;'),
      ('double used=0.,late=.862;', 'double late=.862;'), ('used+=cpu()-begin;', '(void)cpu();'),
      ('double tangent,gain;', 'double tangent;'), ('double old=bestVal;prepare();','prepare();'),
      ('{++wins;best=trial;', '{best=trial;'),
      ('int radius=8,passes,wins,all;', 'int radius=8;'),
      ('double old=bestVal;cur=out;retain();++wins;', 'cur=out;retain();'), ('spent=cpu()-start;', '(void)cpu();'),
      ('ll improves=0,turn=0,stuck=0,same=0,stamp=0;', 'll stamp=0;'),
      ('double orig=cur.value(),record=bestVal;', 'double orig=cur.value();'),
      ('armed=wait.apply(q,r.pivot);', 'wait.apply(q,r.pivot);'),
      ('''if(kbest!=orig){++accepted;turn+=changed;}else ++same;
if(bestVal>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}else{++stuck;''',
        'if(kbest!=orig)++accepted;}else{'),
    ]
    # Restrict to the AL262 control region. Rescue extensions have their own counters.
    a=s.index('int ix[N],po[N]');b=s.index('namespace Fray {',a)
    chunk=s[a:b]
    for u in cuts:chunk=one(chunk,u,'')
    for u,v in changes:chunk=one(chunk,u,v)
    # Unused function-template directions are identical in the upstream AL262 sources.
    for f in ['tryIt','doSwap']:
        anchor='template<bool reverse>[[gnu::always_inline]]inline void '+f
        chunk=one(chunk,anchor,'[[gnu::always_inline]]inline void '+f)
        for arg in ['<false>','<true>']:
            assert f+arg+'(' in chunk
            chunk=chunk.replace(f+arg+'(',f+'(')
    return s[:a]+chunk+s[b:]
def integrate(s):
    return narrow(modify(s,'C'))
