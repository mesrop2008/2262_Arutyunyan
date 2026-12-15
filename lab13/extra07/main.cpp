#include <iostream>

class progression {
public:
    virtual ~progression() = default;
    virtual long long first() = 0;
    virtual long long next() = 0;
};

class arithmetic_progression : public progression {
private:
    long long start;
    long long step;
    long long current;
public:
    arithmetic_progression(long long f, long long s) : start(f), step(s), current(f) {}

    long long first() override {
        current = start;
        return current;
    }

    long long next() override {
        current += step;
        return current;
    }
};

class geometric_progression : public progression {
private:
    long long start;
    long long ratio;
    long long current;
public:
    geometric_progression(long long f, long long r) : start(f), ratio(r), current(f) {}

    long long first() override {
        current = start;
        return current;
    }

    long long next() override {
        current *= ratio;
        return current;
    }
};

class fibonacci_progression : public progression {
private:
    long long f1;
    long long f2;
    long long prev;
    long long curr;
    int step_idx;
public:
    fibonacci_progression(long long a, long long b) : f1(a), f2(b), prev(a), curr(b), step_idx(0) {}

    long long first() override {
        prev = f1;
        curr = f2;
        step_idx = 0;
        return f1;
    }

    long long next() override {
        if (step_idx == 0) {
            step_idx = 1;
            return f2;
        }
        long long nxt = prev + curr;
        prev = curr;
        curr = nxt;
        return curr;
    }
};

int main() {
    progression *p[3];
    p[0] = new arithmetic_progression(1, 2);
    p[1] = new geometric_progression(1, 2);
    p[2] = new fibonacci_progression(1, 1);
    for (int i = 0; i < 3; i++) {
        for (auto x: p) {
            std::cout << x->first();
            for (int j = 0; j < 10; j++) {
                std::cout << ' ' << x->next();
            }
            std::cout << std::endl;
        }
    }
    for (int i = 0; i < 3; i++) {
        delete p[i];
    }
    return 0;
}
