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
    def __init__(self, name: str, config: DatabaseConfig):
        super().__init__(name, config)
        self.initial_program = None

    def add(self, program: EvolvedProgram, iteration: Optional[int] = None, **kwargs) -> str:
        """Add a program to the database."""
        if iteration == 0 or program.iteration_found == 0:
            self.initial_program = program

        self.programs[program.id] = program

        if iteration is not None:
            self.last_iteration = max(self.last_iteration, iteration)

        if self.config.db_path:
            self._save_program(program)

        self._update_best_program(program)

        logger.debug(f"Added program {program.id} to the evolve database")
        return program.id

    def sample(
        self, num_context_programs: Optional[int] = 4, **kwargs
    ) -> Tuple[Dict[str, EvolvedProgram], Dict[str, List[EvolvedProgram]]]:
        """Prefer distributed gains, discount repeated parents, keep the control in view."""
        pop=[p for p in self.programs.values() if p.metrics.get('validity',1)]
        if not pop:
            raise ValueError('No valid parent')
        def merit(p):
            m=p.metrics
            return (m.get('delta',0)+1.6*m.get('without_best',0)
                    +.30*m.get('worst',0))
        def rank(p):
            n=sum(q.parent_id==p.id for q in pop)
            return merit(p)-0.075*n+self.rng.random()*.016+.09*sum(merit(q) for q in pop if q.id==p.parent_id)
        parent=max(pop,key=rank)
        pool=[p for p in pop if p.id!=parent.id]
        pool.sort(key=lambda p:(p.iteration_found==0, merit(p)),reverse=True)
        label=self.REFINE_LABEL if merit(parent)>.05 else ""
        return {label:parent},{"":pool[:num_context_programs or 0]}
# EVOLVE-BLOCK-END
