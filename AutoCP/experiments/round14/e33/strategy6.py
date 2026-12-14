# EVOLVE-BLOCK-START
from skydiscover.optimize.search.evox.database.initial_search_strategy import EvolvedProgram, EvolvedProgramDatabase as Seed


class EvolvedProgramDatabase(Seed):
    """优先复用几张图同时获益的父本。连续未改善时换分支，保留头名作参考。"""

    def sample(self, num_context_programs=4, **kwargs):
        def number(p, key, fallback=0):
            x = p.metrics.get(key)
            return x if isinstance(x, (int, float)) and -1e12 < x < 1e12 else fallback

        def score(p):
            return number(p, "combined_score", -1e10)

        def merit(p):
            return score(p) + .35 * number(p, "without_best") + .2 * number(p, "worst")

        pool = list(self.programs.values())
        if not pool:
            raise ValueError("No programs available")
        valid = [p for p in pool if number(p, "validity", 1) > 0 and score(p) > -1e10] or pool
        ranked = sorted(valid, key=merit, reverse=True)
        recent = sorted(valid, key=lambda p: p.iteration_found)
        leader = ranked[0]
        stalled = len(recent) > 2 and max(map(score, recent[-2:])) <= max(map(score, recent[:-2])) + .01
        tired = stalled and all(p.parent_id == leader.id for p in recent[-2:])
        attempted = {p.parent_id for p in pool}
        near = [p for p in ranked[1:] if merit(p) >= merit(leader) - .34]
        fresh = [p for p in near if p.id not in attempted]
        parent, label = leader, ""
        if tired and near:
            parent = self.rng.choice((fresh or near)[:2])
            label = self.DIVERGE_LABEL
        elif stalled and number(leader, "without_best") > .01:
            label = self.REFINE_LABEL
        elif near and merit(leader) - merit(near[0]) < .08:
            parent = self.rng.choice([leader, near[0]])

        others = [p for p in ranked if p.id != parent.id]
        if others:
            first = others[0]
            other_branch = [p for p in others[1:] if p.parent_id != first.parent_id and p.id != first.parent_id]
            others = [first] + (other_branch or others[1:])[:1]
        return {label: parent}, {"": others[:max(0, num_context_programs or 0)]}
# EVOLVE-BLOCK-END
