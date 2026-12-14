# EVOLVE-BLOCK-START
from skydiscover.optimize.search.evox.database.initial_search_strategy import EvolvedProgram, EvolvedProgramDatabase as Seed


class EvolvedProgramDatabase(Seed):
    """Prefer untested high scorers whose improvement survives removing the best case."""

    def sample(self, num_context_programs=4, **kwargs):
        pool = list(self.programs.values())
        if not pool:
            raise ValueError("No candidates available for sampling")

        def number(p, key, default):
            value = p.metrics.get(key)
            return value if isinstance(value, (int, float)) and -1e10 < value < 1e10 else default

        def score(p):
            return number(p, "combined_score", -1e9)

        def merit(p):
            return score(p) + 0.5 * number(p, "without_best", 0) + 0.25 * number(p, "worst", 0)

        valid = [p for p in pool if number(p, "validity", 1) > 0 and score(p) > -1e9] or pool
        ranked = sorted(valid, key=merit, reverse=True)
        tried = {p.parent_id for p in pool}
        eligible = [p for p in ranked if merit(p) >= merit(ranked[0]) - 0.24]
        fresh = [p for p in eligible if p.id not in tried]
        choices = fresh or eligible
        recent = sorted(valid, key=lambda p: p.iteration_found)
        plateau = len(recent) >= 3 and max(map(score, recent[-2:])) <= max(map(score, recent[:-2])) + 0.01
        focus = plateau and fresh and number(fresh[0], "without_best", 0) > 0.01
        parent = fresh[0] if focus else self.rng.choice(choices[:2])
        label = self.REFINE_LABEL if focus else ""
        others = [p for p in ranked if p.id != parent.id]
        return {label: parent}, {"": others[:min(2, max(0, num_context_programs or 0))]}
# EVOLVE-BLOCK-END
