"""Replay from the repository root with python -B evidence/price-loss/discrete-net/check.py."""
import json
from outer import check_mesh, omega
from region import arc, planes, physical
from net import specs, filter_rows
from grid import grid


def run():
    data = check_mesh()
    arc()
    planes()
    physical()
    prices = specs()
    data["angular"] = [[str(omega[i]),str(c)] for i,c in prices]
    data["K"] = len(data["prices"])+len(prices)
    data["pressure"] = filter_rows(prices)
    data["fees"] = grid(prices)
    return data


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
