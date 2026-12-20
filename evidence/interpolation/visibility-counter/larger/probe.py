"""Necessary margins for the 16 prescribed groups of count examples, not a feasibility test."""
import json


def margins(b, nu):
    seen = 0
    best = (-1e6, None)
    for j in range(25, 70):
        eta = j/1000
        t = eta*nu
        for delta in (.005, .015, .025, .045, .065):
            for rate in (.5, 1., 1.5):
                rho = eta**2+rate*eta*delta
                kappa = .2*eta*delta
                xi = .5*eta*delta
                c = max(1-delta-b*eta, 0)**2-rho*b-delta**2-.002
                for i in range(9,b+1):
                    m = 249-b-i-nu
                    end = (c*(i-nu)+rho*m+(t*t+kappa+xi)*nu-kappa
                           -(i-eta*m-nu*(1+t))**2)
                    if end < best[0]:
                        continue
                    for r in range(26, 96):
                        e = r/100
                        beta = 1+e
                        tau = max((1-e)**2-c,
                                  (max(8*beta-i, 0)**2-c*(i-8))/8,
                                  (max(7*beta+1+t-i, 0)**2-c*(i-8)-t*t)/7 if nu else -10)+.003
                        if tau > e*e-.002:
                            continue
                        p = tau-c
                        g = min(m, round((8*beta-delta-nu*(1+t)+rho/(2*eta))/eta))
                        z8 = (-8*p+rho*g+nu*(t*t+kappa+xi-c)+delta**2
                              -(8*beta-delta-nu*(1+t)-eta*g)**2)
                        g = min(m, round((7*beta-delta+rho/(2*eta))/eta))
                        z7 = -7*p+rho*g+delta**2-(7*beta-delta-eta*g)**2
                        seen += 1
                        gap = min(z8, z7, end)
                        if gap > best[0]:
                            best = gap, [i, m, beta, eta, delta, -c, p, rho, kappa, t, xi]
    return dict(b=b, M=nu, subset=seen, best=best)


if __name__ == "__main__":
    print(json.dumps([margins(b, nu) for b in range(10,18) for nu in (0,1)], indent=2))
