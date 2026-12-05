import re
from collections import deque
from itertools import product
from typing import Callable

def make_button(s: str) -> Callable[[int], int]:
    if (m := re.match(r'\[(\d+)\]', s)) is not None:
        num = int(m.group(1))
        return lambda n: n * 10 + num
    elif (m := re.match(r'\[\*(\d+)\]', s)) is not None:
        num = int(m.group(1))
        return lambda n: n * num
    elif (m := re.match(r'\[/(\d+)\]', s)) is not None:
        num = int(m.group(1))
        return lambda n: n // num
    elif (m := re.match(r'\[(\d+)->(\d+)\]', s)) is not None:
        initial = m.group(1)
        final = m.group(2)
        return lambda n: int(str(n).replace(initial, final))
    elif s == '[oct]':
        return lambda n: int(oct(n)[2:])
    elif s == '[bksp]':
        return lambda n: n // 10

def part1(buttons: list[Callable[[int], int]]) -> int:
    nums = {0}
    for b1, b2, b3 in product(buttons, buttons, buttons):
        n = b1(b2(b3(0)))
        nums.add(n)
    return sum(nums)

def part2(buttons: list[Callable[[int], int]]) -> int:
    nums = {0}
    queue = deque([0])
    while queue:
        n = queue.popleft()
        for button in buttons:
            new_n = button(n)
            if new_n not in nums and new_n < 10000:
                nums.add(new_n)
                queue.append(new_n)
    return sum(nums)

if __name__ == '__main__':
    buttons = [make_button(b) for b in input().split()]
    print(part1(buttons))
    print(part2(buttons))
