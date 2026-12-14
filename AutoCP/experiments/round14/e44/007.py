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
    """Relative improvements supported by several maps get a second branch."""

    def __init__(self, name: str, config: DatabaseConfig):
        super().__init__(name, config)
        self.initial_program = None
        self.visits = {}
        self.peak = -1e20
        self.stale = 0

    def add(self, program: EvolvedProgram, iteration: Optional[int] = None, **kwargs) -> str:
        if iteration == 0 or program.iteration_found == 0:
            self.initial_program = program
        if program.id not in self.programs:
            k = program.parent_id
            self.visits[k] = self.visits.get(k, 0) + 1
            s = self.metric(program, "combined_score")
            if s > self.peak + .01:
                self.peak, self.stale = s, 0
            else:
                self.stale += 1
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
        return (self.metric(p, "delta") + .70 * self.metric(p, "without_best")
                + .15 * self.metric(p, "worst"))

    def sample(
        self, num_context_programs: Optional[int] = 4, **kwargs
    ) -> Tuple[Dict[str, EvolvedProgram], Dict[str, List[EvolvedProgram]]]:
        pool = list(self.programs.values())
        eligible = [p for p in pool if self.metric(p, "validity") > 0] or pool

        champion = max(eligible, key=lambda p: self.metric(p, "delta"))
        # Unused, near-neutral lineages can offer a second independent discovery.
        fresh = [p for p in eligible if not self.visits.get(p.id) and self.metric(p, "delta") >= -.06]
        parent = max(fresh or eligible, key=lambda p: self.support(p) - .07*self.visits.get(p.id, 0))
        label = ""
        if self.stale:
            if self.metric(parent, "delta") > .01 and self.support(parent) > .005:
                label = self.REFINE_LABEL
            else:
                label = self.DIVERGE_LABEL
        options = [p for p in eligible if p.id != parent.id]
        options.sort(key=lambda p: (p.id == champion.id, p.parent_id != parent.parent_id,
                                     self.support(p)), reverse=True)
        return {label: parent}, {"": options[:num_context_programs or 0]}
# EVOLVE-BLOCK-END
