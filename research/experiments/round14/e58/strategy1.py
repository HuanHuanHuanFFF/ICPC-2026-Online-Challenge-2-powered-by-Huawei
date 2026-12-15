# EVOLVE-BLOCK-START
from dataclasses import dataclass
from typing import Any, Dict, List, Optional, Tuple
from skydiscover.optimize.config import DatabaseConfig
from skydiscover.optimize.search.base_database import Program, ProgramDatabase

@dataclass
class EvolvedProgram(Program):
    """Keep the program schema on migration."""

class EvolvedProgramDatabase(ProgramDatabase):
    """Balance aggregate progress with resistance to a single lucky case."""
    def __init__(self, name: str, config: DatabaseConfig):
        super().__init__(name, config)
        self.initial_program = None

    def add(self, program: EvolvedProgram, iteration: Optional[int] = None, **kwargs: Any) -> str:
        if iteration == 0 or program.iteration_found == 0:
            self.initial_program = program
        self.programs[program.id] = program
        if iteration is not None:
            self.last_iteration = max(self.last_iteration, iteration)
        if self.config.db_path:
            self._save_program(program)
        self._update_best_program(program)
        return program.id

    def sample(self, num_context_programs: Optional[int] = 4, **kwargs) -> Tuple[
        Dict[str, EvolvedProgram], Dict[str, List[EvolvedProgram]]
    ]:
        pop = list(self.programs.values())
        def utility(p):
            m = p.metrics
            uses = sum(q.parent_id == p.id for q in pop)
            return (.45 * m.get('delta', -100) + .45 * m.get('without_best', -100)
                    + .10 * m.get('worst', -100) - .11 * uses)
        parent = max(pop, key=utility)
        pool = [p for p in pop if p.id != parent.id]
        pool.sort(key=lambda p: p.metrics.get('combined_score', 0), reverse=True)
        if len(pool) > 2:
            # Include a structurally different lineage as a second reference.
            pool[1:] = sorted(pool[1:], key=lambda p: (p.parent_id != parent.parent_id, utility(p)), reverse=True)
        label = self.REFINE_LABEL if parent.metrics.get('without_best', 0) > 0 and utility(parent) > 0 else ''
        return {label: parent}, {'': pool[:num_context_programs or 0]}
# EVOLVE-BLOCK-END
