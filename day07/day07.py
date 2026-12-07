from enum import Enum
import numpy as np

Edge = Enum('Edge', ['Absolute', 'Relative', 'Between'])

def part2(lines: list[str], dest: str) -> tuple[int, int]:
    edges = []
    variables = set()

    for line in lines:
        line = line.split()
        if len(line) == 4:
            pos = line[0]
            x, y = [int(num) for num in line[3].split(',')]
            edges.append((Edge.Absolute, [pos, x, y]))
            variables.add(pos)
        elif len(line) == 5:
            pos = line[0]
            x, y = [int(num) for num in line[2].split(',')]
            ref = line[4]
            edges.append((Edge.Relative, [pos, x, y, ref]))
            variables.add(pos)
            variables.add(ref)
        elif len(line) == 6:
            pos = line[0]
            ref1 = line[3]
            ref2 = line[5]
            edges.append((Edge.Between, [pos, ref1, ref2]))
            variables.add(pos)
            variables.add(ref1)
            variables.add(ref2)

    variables = list(variables)
    variables.sort()
    var_to_index = {v: i for i, v in enumerate(variables)}

    matrix = np.zeros([len(edges), len(variables)])
    target = np.zeros([len(edges), 1], dtype=complex)

    for row, (edge_type, edge_info) in enumerate(edges):
        match edge_type:
            case Edge.Absolute:
                pos, x, y = edge_info
                matrix[row, var_to_index[pos]] = 1
                target[row, 0] = complex(x, y)
            case Edge.Relative:
                pos, x, y, ref = edge_info
                matrix[row, var_to_index[pos]] = 1
                matrix[row, var_to_index[ref]] = -1
                target[row, 0] = complex(x, y)
            case Edge.Between:
                pos, ref1, ref2 = edge_info
                matrix[row, var_to_index[pos]] = 1
                matrix[row, var_to_index[ref1]] = -0.5
                matrix[row, var_to_index[ref2]] = -0.5

    sol, residuals, rank, singular_values = np.linalg.lstsq(matrix, target)
    point = sol[var_to_index[dest], 0]

    return int(round(point.real, 0)), int(round(point.imag, 0))

if __name__ == '__main__':
    lines = []
    try:
        while True:
            lines.append(input())
    except EOFError:
        pass
    x, y = part2(lines, 'X')
    print(x, y, sep=',')
