"""Record the two earlier, weaker thresholds as independent conditional checks."""
from enclosures import (F,T0,all_vertices,grid_gap,decimal,lower_residual,
                        save,json)

def measure(goal,h):
    bound=T0+h
    assert grid_gap(F(171467,499000),bound)[1]<goal
    gamma=F(50000,399998)
    test=all_vertices(bound,gamma)
    low=min(lower_residual(8,4,a,bound) for a in (F(1,8),gamma))
    assert low>-F('0.000022121')
    extra=(F(1,399992)-F(1,399998))*3710000*(1-F('0.00352'))
    assert extra>F('0.000138')>-low
    Wmax=F(499,7)*(40004+9999*10*gamma-9999*low/F('.07'))
    assert Wmax<3743000
    return dict(goal=str(goal),threshold=str(h),upper=decimal(grid_gap(F(171467,499000),bound)[1],True),
                tests=test,most_negative=decimal(low),forced_cost=decimal(extra),
                effective_price_limit=decimal(Wmax,True),fee_slack_limit=decimal(h*400000*3743000,True))


if __name__=='__main__':
    early=measure(F('8.2139109419659240'),F(589,10**14))
    refined=measure(F('8.21391094197308815'),F(5018,10**15))
    assert F(early['fee_slack_limit'])<F('8.82') and F(refined['fee_slack_limit'])<F('7.514')
    print(early,refined)
    save('weaker.json',(json.dumps([early,refined],indent=2)+'\n').encode())
