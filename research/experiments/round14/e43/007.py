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
    """在小种群中保留所有程序，按收益稳健性和亲缘选择。"""

    def __init__(self, name: str, config: DatabaseConfig):
        super().__init__(name, config)
        self.initial_program = None
        self.uses = {}
        self.high = float('-inf')
        self.stale = 0

    @staticmethod
    def metric(p, key, fallback=0.0):
        value = p.metrics.get(key)
        return float(value) if isinstance(value, (int, float)) else fallback

    def add(self, program: EvolvedProgram, iteration: Optional[int] = None, **kwargs) -> str:
        if iteration == 0 or program.iteration_found == 0:
            self.initial_program = program
        if program.id not in self.programs:
            parent = program.parent_id
            self.uses[parent] = self.uses.get(parent, 0) + 1
            score = self.metric(program, 'combined_score')
            self.stale = 0 if score > self.high + .16 else self.stale + 1
            self.high = max(self.high, score)
        self.programs[program.id] = program
        if iteration is not None:
            self.last_iteration = max(self.last_iteration, iteration)
        if self.config.db_path:
            self._save_program(program)
        self._update_best_program(program)
        return program.id

    def sample(
        self, num_context_programs: Optional[int] = 4, **kwargs
    ) -> Tuple[Dict[str, EvolvedProgram], Dict[str, List[EvolvedProgram]]]:
        pool = [p for p in self.programs.values() if self.metric(p, 'validity')]
        if not pool:
            pool = list(self.programs.values())
        if not pool:
            raise ValueError("No candidates available")
        score = lambda p: self.metric(p, 'combined_score')
        best = max(pool, key=score)
        used = lambda p: self.uses.get(p.id, 0)
        near = [p for p in pool if score(p) >= score(best) - .16]
        label = ""
        # 首选跨图均衡的高分叶子。没有足够信号才换用分支近期未用的父本。
        def trust(p):
            return (self.metric(p, 'without_best') + self.metric(p, 'worst')
                    + .35 * self.metric(p, 'delta') - .09 * used(p))
        strong = [p for p in near if self.metric(p, 'without_best') > .01
                  and self.metric(p, 'worst') > -.05 and not used(p)]
        if strong:
            parent = max(strong, key=trust)
            if self.stale >= 2:
                label = self.REFINE_LABEL
        elif self.stale >= 2:
            parent = max(near, key=lambda p: (not used(p), trust(p)))
            label = self.DIVERGE_LABEL
        else:
            parent = max(near, key=trust)
        # 与直接父本作差，另取一个权衡不同的亲缘分支。
        rest = [p for p in pool if p.id != parent.id]
        rest.sort(key=lambda p: (p.id == parent.parent_id, p.id == best.id,
                                 p.parent_id != parent.parent_id, trust(p)), reverse=True)
        return {label: parent}, {"": rest[:num_context_programs or 0]}


# EVOLVE-BLOCK-END
