#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

using namespace std;

template <typename V>
class BSTreeDict : public Dict<V> {
private:
    BSTree<TableEntry<V>>* tree;

public:
    BSTreeDict() {
        tree = new BSTree<TableEntry<V>>();
    }

    ~BSTreeDict() {
        delete tree;
    }

    int entries() const override {
        return tree->size();
    }

    V operator[](string key) {
        return search(key);
    }

    V search(string key) const override {
        TableEntry<V> target(key);
        return tree->search(target).value;
    }

    void insert(string key, V value) override {
        TableEntry<V> entry(key, value);
        tree->insert(entry);
    }

    V remove(string key) override {
        TableEntry<V> target(key);
        V val = tree->search(target).value;
        tree->remove(target);
        return val;
    }

    friend ostream& operator<<(ostream &out, const BSTreeDict<V> &bs) {
        out << *(bs.tree);
        return out;
    }
};

#endif
