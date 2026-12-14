# EVOLVE-BLOCK-START
from skydiscover.optimize.search.evox.database.initial_search_strategy import EvolvedProgram, EvolvedProgramDatabase as Seed


class EvolvedProgramDatabase(Seed):
    """Consolidate a new specialist by contrasting it against more consistent alternatives."""

    def sample(self, num_context_programs=4, **kwargs):
        all_programs = list(self.programs.values())
        if not all_programs:
            raise ValueError("No candidates available for sampling")

        def number(p, key, fallback=0):
            v = p.metrics.get(key)
            return v if isinstance(v, (int, float)) and -1e9 < v < 1e9 else fallback

        def score(p):
            return number(p, "combined_score", -1e9)

        def stable(p):
            return score(p) + 0.4 * number(p, "worst") + 0.5 * number(p, "without_best")

        live = [p for p in all_programs if number(p, "validity", 1) > 0 and score(p) > -1e9] or all_programs
        ranked = sorted(live, key=stable, reverse=True)
        top = max(live, key=score)
        used = {p.parent_id for p in all_programs}
        rest = [p for p in live if p.id != top.id]
        rising = rest and score(top) > max(map(score, rest)) + 0.01 and top.id not in used
        if rising:
            parent = top
        else:
            band = [p for p in ranked if stable(p) >= stable(ranked[0]) - 0.18]
            parent = self.rng.choice(([p for p in band if p.id not in used] or band)[:2])

        context = [p for p in ranked if p.id != parent.id][:2]
        return {"": parent}, {"": context[:max(0, num_context_programs or 0)]}
# EVOLVE-BLOCK-END
