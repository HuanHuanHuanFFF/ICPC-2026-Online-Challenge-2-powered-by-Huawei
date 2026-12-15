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
        def score(p, key='delta'):
            value = p.metrics.get(key)
            return float(value) if isinstance(value, (int, float)) else -1000.
        def utility(p):
            uses = sum(q.parent_id == p.id for q in pop)
            lineage = self.programs.get(p.parent_id)
            origin = score(lineage) if lineage is not None else 0.
            return .68 * score(p) + .17 * origin + .15 * score(p, 'worst') - .076 * uses
        parent = max(pop, key=utility)
        pool = sorted((p for p in pop if p.id != parent.id), key=score, reverse=True)
        if len(pool) > 2:
            pool[1:] = sorted(pool[1:], key=lambda q: (q.parent_id != parent.parent_id, score(q,'worst')), reverse=True)
        return {'': parent}, {'': pool[:num_context_programs or 0]}
# EVOLVE-BLOCK-END
