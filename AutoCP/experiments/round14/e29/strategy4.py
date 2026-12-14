# EVOLVE-BLOCK-START
from skydiscover.optimize.search.evox.database.initial_search_strategy import EvolvedProgram, EvolvedProgramDatabase as Seed


class EvolvedProgramDatabase(Seed):
    """Reuse the seed database. Reward gains spread across cases and revisit an ancestor after a failed fork."""

    def sample(self, num_context_programs=4, **kwargs):
        programs = list(self.programs.values())
        if not programs:
            raise ValueError("No candidates available for sampling")

        def metric(p, key, fallback=0):
            v = p.metrics.get(key)
            return v if isinstance(v, (int, float)) and -1e9 < v < 1e9 else fallback

        def score(p):
            return metric(p, "combined_score", -1e9)

        def quality(p):
            return score(p) + 0.55 * metric(p, "without_best") + 0.20 * metric(p, "worst")

        valid = [p for p in programs if metric(p, "validity", 1) > 0 and score(p) > -1e9] or programs
        by_time = sorted(valid, key=lambda p: p.iteration_found)
        ranked = sorted(valid, key=quality, reverse=True)
        best = ranked[0]
        stalled = len(valid) >= 3 and max(map(score, by_time[-2:])) <= max(map(score, by_time[:-2])) + 0.01
        same = stalled and all(p.parent_id == best.id for p in by_time[-2:])
        ancestors = [p for p in ranked if p.id == best.parent_id and quality(p) >= quality(best) - 0.33]
        label = ""
        if same and ancestors:
            parent = ancestors[0]
            label = self.DIVERGE_LABEL
        elif stalled and metric(best, "without_best") > 0.01 and best.id != by_time[-1].parent_id:
            parent = best
            label = self.REFINE_LABEL
        else:
            eligible = [p for p in ranked if quality(p) >= quality(best) - 0.17]
            unused = [p for p in eligible if all(q.parent_id != p.id for q in by_time[-2:])]
            parent = self.rng.choice((unused or eligible)[:2])

        others = [p for p in ranked if p.id != parent.id]
        examples = others[:1]
        if len(others) > 1 and not same:
            different = [p for p in others[1:] if p.parent_id != examples[0].parent_id]
            examples.append(self.rng.choice(different or others[1:]))
        return {label: parent}, {"": examples[:max(0, num_context_programs or 0)]}
# EVOLVE-BLOCK-END
