// key.h
#pragma once

class Key {
private:
    int key;

public:
    static int comparisons;
    static int assignments;

    Key(int x = 0);

    int the_key() const;

    Key& operator=(const Key& other);
};

bool operator==(const Key &x, const Key &y);
bool operator>(const Key &x, const Key &y);
bool operator<(const Key &x, const Key &y);
bool operator>=(const Key &x, const Key &y);
bool operator<=(const Key &x, const Key &y);
bool operator!=(const Key &x, const Key &y);

typedef Key Record;