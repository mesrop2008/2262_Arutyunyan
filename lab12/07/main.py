class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"Point({self.x}, {self.y})"


p = Point(3, 4)
print(p)
print("__dict__:", p.__dict__)
print("__class__:", p.__class__)
