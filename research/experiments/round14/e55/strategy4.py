# EVOLVE-BLOCK-START
import logging
from dataclasses import dataclass
from typing import Dict, List, Optional, Tuple
from skydiscover.optimize.config import DatabaseConfig
from skydiscover.optimize.search.base_database import Program, ProgramDatabase


logger = logging.getLogger(__name__)

@dataclass
class EvolvedProgram(Program):
    """Program for the evolved database."""


class EvolvedProgramDatabase(ProgramDatabase):
    """Use the stronger reproducible branch, contrasting with a different family."""

    def __init__(self, name: str, config: DatabaseConfig):
        super().__init__(name, config)
        self.initial_program = None
        self.trials = {}
        self.peak = -1e20
        self.stale = 0

    def add(self, program: EvolvedProgram, iteration: Optional[int] = None, **kwargs) -> str:
        if iteration == 0 or program.iteration_found == 0:
            self.initial_program = program
        if program.id not in self.programs:
            score = self.metric(program, "combined_score")
            if score > self.peak + .01:
                self.peak, self.stale = score, 0
            else:
                self.stale += 1
            k = program.parent_id
            self.trials[k] = self.trials.get(k, 0) + 1
        self.programs[program.id] = program
        if iteration is not None:
            self.last_iteration = max(self.last_iteration, iteration)
        if self.config.db_path:
            self._save_program(program)
        self._update_best_program(program)
        return program.id

    @staticmethod
    def metric(p, key):
        value = p.metrics.get(key)
        return float(value) if isinstance(value, (int, float)) else -1e5

    def support(self, p):
        return (.55 * self.metric(p, "delta") + .45 * self.metric(p, "without_best")
                + .35 * self.metric(p, "worst"))

    def sample(
        self, num_context_programs: Optional[int] = 4, **kwargs
    ) -> Tuple[Dict[str, EvolvedProgram], Dict[str, List[EvolvedProgram]]]:
        pool = [p for p in self.programs.values() if self.metric(p, "validity") > 0]
        pool = pool or list(self.programs.values())
        def rank(q):
            previous = self.programs.get(q.parent_id)
            baseline = self.support(previous) if previous else 0.
            return self.support(q) + .12 * baseline - .07 * self.trials.get(q.id, 0)

        p = max(pool, key=rank)
        label = ""
        if self.stale >= 2 and self.trials.get(p.id, 0) < 2:
            label = self.REFINE_LABEL if self.support(p) > .05 else self.DIVERGE_LABEL
        options = [q for q in pool if q.id != p.id]
        options.sort(key=lambda q: (self.support(q), q.iteration_found), reverse=True)
        if len(options) > 1:
            newest = max(options[1:], key=lambda q: (q.parent_id != p.parent_id, self.metric(q, "delta")))
            options.remove(newest)
            options.insert(1, newest)
        return {label: p}, {"": options[:num_context_programs or 0]}
# EVOLVE-BLOCK-END
