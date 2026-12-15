class Progression:
    def first(self):
        raise NotImplementedError

    def next(self):
        raise NotImplementedError


class ArithmeticProgression(Progression):
    def __init__(self, start, step):
        self.start = start
        self.step = step
        self.current = start

    def first(self):
        self.current = self.start
        return self.current

    def next(self):
        self.current += self.step
        return self.current


class GeometricProgression(Progression):
    def __init__(self, start, ratio):
        self.start = start
        self.ratio = ratio
        self.current = start

    def first(self):
        self.current = self.start
        return self.current

    def next(self):
        self.current *= self.ratio
        return self.current


class FibonacciProgression(Progression):
    def __init__(self, f1, f2):
        self.f1 = f1
        self.f2 = f2
        self.prev = f1
        self.curr = f2
        self.step_idx = 0

    def first(self):
        self.prev = self.f1
        self.curr = self.f2
        self.step_idx = 0
        return self.f1

    def next(self):
        if self.step_idx == 0:
            self.step_idx = 1
            return self.f2
        nxt = self.prev + self.curr
        self.prev = self.curr
        self.curr = nxt
        return self.curr


p = [
    ArithmeticProgression(1, 2),
    GeometricProgression(1, 2),
    FibonacciProgression(1, 1),
]

for _ in range(3):
    for x in p:
        vals = [str(x.first())]
        for _ in range(10):
            vals.append(str(x.next()))
        print(" ".join(vals))
