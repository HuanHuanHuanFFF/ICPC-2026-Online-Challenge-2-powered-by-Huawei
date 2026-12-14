# EVOLVE-BLOCK-START
from skydiscover.optimize.search.evox.database.initial_search_strategy import EvolvedProgram, EvolvedProgramDatabase as Seed


class EvolvedProgramDatabase(Seed):
    """Try near-best leaves before revisiting an ancestor. Contrast with a different family."""

    def sample(self, num_context_programs=4, **kwargs):
        candidates = list(self.programs.values())
        if not candidates:
            raise ValueError("No candidates available for sampling")

        def number(p, name, missing=0):
            x = p.metrics.get(name)
            return x if isinstance(x, (int, float)) and -1e9 < x < 1e9 else missing

        def quality(p):
            return number(p, "combined_score", -1e9) + 0.2 * number(p, "worst") + 0.3 * number(p, "without_best")

        live = [p for p in candidates if number(p, "validity", 1) > 0 and quality(p) > -1e8] or candidates
        ranked = sorted(live, key=quality, reverse=True)
        best = ranked[0]
        used = [p.parent_id for p in candidates]
        band = [p for p in ranked if quality(p) >= quality(best) - 0.22]
        leaves = [p for p in band if p.id not in used]
        if leaves:
            almost = [p for p in leaves if quality(p) >= quality(leaves[0]) - 0.04]
            parent = self.rng.choice(almost)
        else:
            recent = max(live, key=lambda x: x.iteration_found)
            others = [p for p in band if p.id != recent.parent_id]
            parent = self.rng.choice((others or band)[:2])

        examples = [p for p in ranked if p.id != parent.id][:1]
        if examples:
            contrast = [p for p in ranked if p.id not in (parent.id, examples[0].id) and p.parent_id != parent.parent_id]
            if contrast:
                examples.append(self.rng.choice(contrast[:2]))
        return {"": parent}, {"": examples[:max(0, num_context_programs or 0)]}
# EVOLVE-BLOCK-END
