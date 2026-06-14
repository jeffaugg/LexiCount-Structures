template <typename K, typename V>
class Dictionary {
public:
    virtual void add (const K& key, const V& value) = 0;
    virtual V* get (const K& key) const = 0;
};