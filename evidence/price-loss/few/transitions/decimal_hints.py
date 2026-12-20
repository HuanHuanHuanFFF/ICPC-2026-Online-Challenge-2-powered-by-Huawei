"""Tentative roots only. The proof checks each bracket without these iterations."""
from decimal import Decimal as D, localcontext


def coefficient(t, prev):
    e = t.exp()
    x = 1 - t/(e-1)
    for _ in range(10):
        y = x.exp()
        z = x*(e-y)/(prev*(e-1)*y + (t-x)*(y-1))
        residual = (1-x)*e - z*(1+t-x) - (1-z)*y
        if abs(residual) < D("1e-62"):
            break
        x += residual/(e-z+(1-z)*y)
    return prev*z, x


def low(t):
    tau = min(t, D(1))
    sigma, x2 = coefficient(t, tau*(-tau).exp())
    eta, x3 = coefficient(t, sigma)
    b = D(".6")
    for _ in range(12):
        residual = 1/b-1+b.ln()-eta
        if abs(residual) < D("1e-62"):
            break
        b += residual*b*b/(1-b)
    zeta = eta/sigma
    height = b*(zeta*t+(1-zeta)*x3)/(1-(-t).exp())
    u = x3
    for _ in range(10):
        residual = 1-u-(u-t).exp()
        if abs(residual) < D("1e-62"):
            break
        u += residual/(1+(u-t).exp())
    return x2, x3, b, u, height, sigma


def eq(sigma, b, L):
    v = (-L).exp()
    m = -b.ln()
    d = 1-b-b*m
    a = d/sigma
    w, c = b-a, a-v
    x = (1-v-a*L)/w
    ex = x.exp()
    phi = b*(1-x)-v
    F = (v+b*x)/ex-v-d
    G = c*phi - v*w*(ex-1)
    xL = -c/w
    xb = ((L-x)*m/sigma-x)/w
    Fb = (x+phi*xb)/ex+m
    FL = (v*(ex-1)+phi*xL)/ex
    Gx = -c*b-v*w*ex
    Gb = c*(1-x)-v*(ex-1)-(phi+v*(ex-1))*m/sigma+Gx*xb
    GL = v*(phi+c+w*(ex-1))+Gx*xL
    return F, G, Fb, FL, Gb, GL


def high(sigma):
    b = D(".603") - D(".53")*(sigma-D(".19"))
    L = D("1.47") + D("4.4")*(sigma-D(".19"))
    for _ in range(12):
        F, G, Fb, FL, Gb, GL = eq(sigma, b, L)
        if max(abs(F), abs(G)) < D("1e-62"):
            break
        det = Fb*GL-FL*Gb
        b -= (F*GL-FL*G)/det
        L -= (Fb*G-F*Gb)/det
    return b, L


def critical(sigma, b, L):
    for _ in range(3):
        _, G, _, _, _, GL = eq(sigma, b, L)
        L -= G/GL
    return L


def sample(t, include_high):
    with localcontext() as ctx:
        ctx.prec = 70
        x2, x3, b, u, _, sigma = low(t)
        hints = dict(x2=x2, x3=x3, b=b, u=u)
        if include_high:
            h, L = high(sigma)
            h = h.quantize(D("1e-55"))
            lows = [critical(sigma, h+d, L) for d in (D("-1e-44"), D("1e-44"))]
            hints.update(h=h, L=L, lows=lows)
    return hints


def secant(fn, x, y):
    val = fn(x)
    for _ in range(12):
        v = fn(y)
        if abs(v) < D("1e-56"):
            break
        x, y, val = y, y-v*(y-x)/(v-val), v
    return y


def end_switch(k, at_rho):
    def residual(t):
        tau = min(t, D(1))
        s = tau*(-tau).exp()
        for _ in range(1, k):
            s, _ = coefficient(t, s)
        if not at_rho:
            return (t.exp()-1-t-s)/(t*t)
        rho = (1-(-t).exp())/t
        return (1/rho-1+rho.ln()-s)/(t*t)

    return secant(residual, D(".9") if at_rho else D(".18"),
                  D("1.9") if at_rho else D(".73"))


if __name__ == "__main__":
    with localcontext() as ctx:
        ctx.prec = 70
        print(secant(lambda t: low(t)[4]-1, D("1.40"), D("1.42")))
        print(secant(lambda t: high(low(t)[5])[1]-t, D("1.44"), D("1.46")))
        for k in range(1, 4):
            print(k, end_switch(k, False), end_switch(k, True))
