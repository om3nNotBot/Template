#include <iostream>
#include <string>
using namespace std;

template <typename PairTKey, typename PairTValue>
class KeyValuePair {
public:
    PairTKey key;
    PairTValue value;

    KeyValuePair() : key(), value() {}

    KeyValuePair(const PairTKey key, const PairTValue value)
        : key(key), value(value) {
    }

    PairTValue& operator[](PairTKey key) {
        return value;
    }
};

template <typename TKey, typename TValue>
class Dictionary {
public:
    Dictionary() {
        _pairs = new KeyValuePair<TKey, TValue>[_capacity];
    }

    TValue& item(const TKey key) {
        for (size_t i = 0; i < _count; i++) {
            if (_pairs[i].key == key)
                return _pairs[i].value;
        }
        throw "Key not found";
    }

    TValue& operator[](const TKey key) {
        for (size_t i = 0; i < _count; i++) {
            if (_pairs[i].key == key)
                return _pairs[i].value;
        }

        if (_count == _capacity) {
            _capacity *= 2;
            KeyValuePair<TKey, TValue>* newPairs =
                new KeyValuePair<TKey, TValue>[_capacity];

            for (size_t i = 0; i < _count; i++)
                newPairs[i] = _pairs[i];

            delete[] _pairs;
            _pairs = newPairs;
        }

        _pairs[_count] = { key, TValue() };
        return _pairs[_count++].value;
    }

    void add(const KeyValuePair<TKey, TValue> pair) {
        add(pair.key, pair.value);
    }

    void add(const TKey key, const TValue value) {
        if (_count == _capacity) {
            _capacity *= 2;
            KeyValuePair<TKey, TValue>* newPairs =
                new KeyValuePair<TKey, TValue>[_capacity];

            for (size_t i = 0; i < _count; i++)
                newPairs[i] = _pairs[i];

            delete[] _pairs;
            _pairs = newPairs;
        }

        _pairs[_count++] = { key, value };
    }

    size_t count() const {
        return _count;
    }

    size_t capacity() const {
        return _capacity;
    }

    TKey* keys() {
        TKey* arr = new TKey[_count];
        for (size_t i = 0; i < _count; i++)
            arr[i] = _pairs[i].key;
        return arr;
    }

    TValue* values() {
        TValue* arr = new TValue[_count];
        for (size_t i = 0; i < _count; i++)
            arr[i] = _pairs[i].value;
        return arr;
    }

    KeyValuePair<TKey, TValue>* items() {
        return _pairs;
    }

    void clear() {
        _count = 0;
    }

    bool containsKey(const TKey key) const {
        for (size_t i = 0; i < _count; i++)
            if (_pairs[i].key == key) return true;
        return false;
    }

    bool containsValue(const TValue value) const {
        for (size_t i = 0; i < _count; i++)
            if (_pairs[i].value == value) return true;
        return false;
    }

    bool remove(const TKey key) {
        for (size_t i = 0; i < _count; i++) {
            if (_pairs[i].key == key) {
                for (size_t j = i; j < _count - 1; j++)
                    _pairs[j] = _pairs[j + 1];
                _count--;
                return true;
            }
        }
        return false;
    }

private:
    KeyValuePair<TKey, TValue>* _pairs = nullptr;
    size_t _count = 0;
    size_t _capacity = 5;
};

int main() {
    Dictionary<int, string> dict;

    dict.add(1, "Apple");
    dict.add(2, "Orange");

    cout << dict[1] << endl;

    dict[1] = "Banana";
    cout << dict[1] << endl;

    dict[3] = "Cherry";
    cout << dict[3] << endl;

    cout << "Count: " << dict.count() << endl;

    if (dict.containsKey(2))
        cout << "Key 2 var" << endl;

    dict.remove(2);

    if (!dict.containsKey(2))
        cout << "Key 2 silindi" << endl;

    return 0;
}