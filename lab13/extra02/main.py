class Box:
    def __init__(self, length, width, height):
        self.length = length
        self.width = width
        self.height = height

    def volume(self):
        return self.length * self.width * self.height


class ExtBox(Box):
    def __init__(self, length, width, height, thickness):
        super().__init__(length, width, height)
        self.thickness = thickness

    def volume(self):
        il = max(0.0, self.length - 2.0 * self.thickness)
        iw = max(0.0, self.width - 2.0 * self.thickness)
        ih = max(0.0, self.height - 2.0 * self.thickness)
        return il * iw * ih


class Contents:
    def __init__(self, price, fragility):
        self.price = price
        self.fragility = fragility

    def delivery_price(self):
        return self.price * (0.1 if self.fragility else 0.05)


class Package(ExtBox, Contents):
    def __init__(self, length, width, height, thickness, price, fragility):
        ExtBox.__init__(self, length, width, height, thickness)
        Contents.__init__(self, price, fragility)

    def delivery_price(self):
        base = Contents.delivery_price(self)
        vol_fee = self.length * self.width * self.height * 0.02
        return base + vol_fee


p = Package(10.0, 6.0, 4.0, 0.5, 1000.0, True)
print("volume:", p.volume())
print("delivery_price:", p.delivery_price())
print("MRO:", [cls.__name__ for cls in Package.__mro__])
