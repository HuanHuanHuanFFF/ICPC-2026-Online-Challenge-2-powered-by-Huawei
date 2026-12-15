"""Generate a minimal single-file V5 derivative; no writes outside build/cf2291/budget13/."""
import argparse
import difflib
from lab import OUT, V5, compile_cpp


RESET = """        if (penalty < 0 && cur.cost > budget) {
            cur = best;
            refresh(1, n);
        }
"""


def replace(text, a, b):
    assert text.count(a) == 1, a
    return text.replace(a, b)


def solver(mode, src=None):
    """Pass a V5-derived source string as src when composing local experiments."""
    if src is None:
        src = V5.read_text(encoding="utf-8")
    if mode == "A":
        return src
    # Minimize hot-loop overhead. Same hard checks and same score as V5.
    # Only the objective delta's denominator changes, never the constraint.
    if mode in ("X", "Y", "E"):
        src = replace(src, "int moved;", """int moved;
// Scaled cost denominator for the three annealing kernels only.
double softBudget;
""")
        src = replace(src, "double delta = -dc / double(budget);", "double delta = -dc / softBudget;")
        src = replace(src, "- w(x, y) - dc / double(budget);", "- w(x, y) - dc / softBudget;")
        src = replace(src, "const double rate = 1.0 / budget;", "const double rate = 1.0 / softBudget;")
        # The same scaled denominator applies to the hinge. Its coefficient is now 0.35.
        hinge = "- max(0LL, cur.cost - budget)) / budget;"
        assert src.count(hinge) == 2
        src = src.replace(hinge, "- max(0LL, cur.cost - budget)) / softBudget;")
        src = replace(src, "    prepare();", "    softBudget = double(budget);\n    prepare();")
    ctrl = RESET
    if mode in ("X", "Y", "Z"):
        activation = """        static int streak;
        static double pressure;
        streak = cur.cost > budget ? streak + 1 : 0;
        if (!pressure && streak >= 12 && t0 < 0.80 && penalty > 0) pressure = 8;
        bool active = pressure > 0;
"""
        update = """                double distance = (cur.cost - budget) / double(max(1LL, budget - cheapest.cost));
                pressure = clamp(pressure * exp(clamp(0.42 * distance, -0.12, 0.12)), 1., 512.);
""" if mode == "X" else """                pressure = clamp(pressure * (cur.cost > budget ? 1.12 : 0.90), 1., 512.);
"""
        soft = """            softBudget = budget / pressure;
            penalty = 0.35;
""" if mode != "Z" else """            penalty = pressure;
"""
        hard = "            softBudget = double(budget);\n" if mode != "Z" else ""
        ctrl = activation + """        static int tick;
        if (active && t0 < 0.84) {
            if ((tick & 3) == 0) {
""" + update + """            }
""" + soft + """        } else if (active) {
""" + hard + """            penalty = -1;
        }
        ++tick;
""" + RESET
    if mode == "E":
        ctrl = """        // The common denominator B/lambda prices both the base term and excess.
        static const bool active = best.cost > 0.984 * budget || cheapest.cost > 0.96 * budget;
        if (active) {
            static int tick;
            static double pressure = clamp(0.08 * budget / max(1LL, budget - cheapest.cost), 1., 128.);
            if (t0 < 0.84) {
                if ((tick++ & 3) == 0) {
                    double distance = (cur.cost - budget) / double(max(1LL, budget - cheapest.cost));
                    pressure = clamp(pressure * exp(clamp(0.42 * distance, -0.12, 0.12)), 1., 512.);
                    softBudget = budget / pressure;
                }
                penalty = 0.35;
            } else {
                softBudget = double(budget);
                penalty = -1;
                if (cur.cost > budget) {
                    cur = best;
                    refresh(1, n);
                }
            }
        }
"""
    return replace(src, "        samples += 256;", ctrl + "        samples += 256;")


def build(mode):
    src = solver(mode)
    OUT.mkdir(parents=True, exist_ok=True)
    patch = difflib.unified_diff(V5.read_text(encoding="utf-8").splitlines(True), src.splitlines(True),
                                 "CF2291A-Legacy-Start-Unknown-V5.cpp", f"b13_{mode}.cpp")
    (OUT / f"b13_{mode}.diff").write_text("".join(patch), encoding="utf-8")
    return compile_cpp(src, f"b13_{mode}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("mode", choices=list("ABEXYZ"))
    build(parser.parse_args().mode)
