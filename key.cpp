// key.cpp
#include "key.h"

int Key::comparisons = 0;
int Key::assignments = 0;

Key::Key(int x) : key(x) {}

int Key::the_key() const {
    return key;
}

Key& Key::operator=(const Key& other)
{
    if (this != &other)
    {
        key = other.key;
        assignments++;
    }
    return *this;
}

bool operator==(const Key &x, const Key &y) {
    Key::comparisons++;
    return x.the_key() == y.the_key();
}

bool operator>(const Key &x, const Key &y) {
    Key::comparisons++;
    return x.the_key() > y.the_key();
}

bool operator<(const Key &x, const Key &y) {
    Key::comparisons++;
    return x.the_key() < y.the_key();
}

bool operator>=(const Key &x, const Key &y)
{
    Key::comparisons++;
    return x.the_key() >= y.the_key();
}

bool operator<=(const Key &x, const Key &y)
{
    Key::comparisons++;
    return x.the_key() <= y.the_key();
}

bool operator!=(const Key &x, const Key &y)
{
    Key::comparisons++;
    return x.the_key() != y.the_key();
}