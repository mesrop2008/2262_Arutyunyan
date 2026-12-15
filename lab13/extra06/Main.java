interface Printable {
    void print();
}

interface Scalable {
    void scale(double factor);
}

class Square implements Printable, Scalable {
    private double side;

    public Square(double side) {
        this.side = side;
    }

    public void print() {
        System.out.println("Square side=" + side);
    }

    public void scale(double factor) {
        side *= factor;
    }
}

public class Main {
    public static void main(String[] args) {
        Square sq = new Square(4.0);
        sq.print();
        sq.scale(2.5);
        sq.print();
    }
}
