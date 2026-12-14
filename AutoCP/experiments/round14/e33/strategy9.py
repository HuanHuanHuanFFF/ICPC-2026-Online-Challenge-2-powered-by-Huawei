# EVOLVE-BLOCK-START
from skydiscover.optimize.search.evox.database.initial_search_strategy import EvolvedProgram, EvolvedProgramDatabase as Seed


class EvolvedProgramDatabase(Seed):
    """从近期未尝试的近优解中优先挑选四图皆有支持的分支。"""

    def sample(self, num_context_programs=4, **kwargs):
        def number(p, key, fallback=0):
            v = p.metrics.get(key)
            return v if isinstance(v, (float, int)) and -1e10 < v < 1e10 else fallback

        def score(p):
            return number(p, "combined_score", -1e9)

        pool = list(self.programs.values())
        if not pool:
            raise ValueError("No programs available")
        valid = [p for p in pool if number(p, "validity", 1) > 0 and score(p) > -1e9] or pool
        ranked = sorted(valid, key=score, reverse=True)
        near = [p for p in ranked if score(p) >= score(ranked[0]) - .19]
        tried = {p.parent_id for p in pool}
        leaves = [p for p in near if p.id not in tried and number(p, "worst") >= 0]
        choices = leaves or near
        best_floor = max(number(p, "without_best") for p in choices)
        parent = self.rng.choice([p for p in choices if number(p, "without_best") >= best_floor - .016])
        recent = sorted(valid, key=lambda p: p.iteration_found)
        plateau = len(recent) >= 4 and max(map(score, recent[-3:])) <= max(map(score, recent[:-3])) + .01
        label = self.REFINE_LABEL if plateau and parent in leaves and best_floor > .01 else ""
        other = [p for p in ranked if p.id != parent.id]
        return {label: parent}, {"": other[:min(2, max(0, num_context_programs or 0))]}
# EVOLVE-BLOCK-END
