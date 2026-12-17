#ifndef DICT_H
#define DICT_H

#include <string>

using namespace std;

template <typename V>
class Dict {
public:
    virtual void insert(string key, V value) = 0;
    virtual V search(string key) const = 0;
    virtual V remove(string key) = 0;
    virtual int entries() const = 0;
    virtual ~Dict() = default;
};

#endif
