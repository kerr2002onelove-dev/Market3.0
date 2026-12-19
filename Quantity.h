#pragma once

class Quantity {
public:
    explicit Quantity(int value = 0);

    int Value() const;

    void Change(int delta);

private:
    int value_;
};
