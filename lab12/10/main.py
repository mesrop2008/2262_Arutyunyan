import math


class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"Point({self.x}, {self.y})"


class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return f"Rectangle({self.p1}, {self.p2})"


def area(self):
    width = abs(self.p2.x - self.p1.x)
    height = abs(self.p1.y - self.p2.y)
    return width * height


Rectangle.area = area


class Segment:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return f"Segment({self.p1}, {self.p2})"

    def length(self):
        dx = self.p2.x - self.p1.x
        dy = self.p2.y - self.p1.y
        return math.hypot(dx, dy)


seg = Segment(Point(0, 0), Point(3, 4))
print("seg:", seg, "length:", seg.length())

obj = Rectangle(Point(1, 5), Point(4, 1))
print("before:", obj, "type:", type(obj), "area:", obj.area())

obj.__class__ = Segment
print("after:", obj, "type:", type(obj), "length:", obj.length())
print("has area after change:", hasattr(obj, "area"))
