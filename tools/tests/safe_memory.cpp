#include "Common/SafeMemory.h"

struct Item
{
    static int alive;
    int value;
    Item() : value(3) { ++alive; }
    ~Item() { --alive; }
};
int Item::alive = 0;

typedef char OwnerSize[sizeof(ScopedPtr<Item>) == sizeof(Item*) ? 1 : -1];
typedef char ArraySize[sizeof(ScopedArray<Item>) == sizeof(Item*) ? 1 : -1];
typedef char ViewSize[sizeof(SafeSpan<int>) == sizeof(int*) + sizeof(size_t) ? 1 : -1];

static int early()
{
    ScopedPtr<Item> local(new Item);
    return local->value;
}

int main()
{
    if (early() != 3 || Item::alive != 0)
        return 1;
    {
        ScopedPtr<Item> first(new Item);
        first.reset(first.get());
        if (Item::alive != 1 || (*first).value != 3)
            return 2;
        ScopedPtr<Item> next(first.release());
        if (first.get() || !next.get())
            return 3;
        next.reset(new Item);
        if (Item::alive != 1)
            return 4;
        next.reset();
        next.reset();
        ScopedArray<Item> array(new Item[4]);
        array.reset(array.get());
        ScopedArray<Item> owner(array.release());
        if (array.get() || Item::alive != 4)
            return 5;
        SafeSpan<Item> view(owner.get(), 4);
        view[3].value = 9;
        if (owner[3].value != 9 || view.try_get(4) || view.try_get((size_t)-1))
            return 6;
        owner.reset(new Item[2]);
        if (Item::alive != 2)
            return 7;
    }
    int values[3] = { 1, 2, 3 };
    SafeSpan<int> span(values);
    SafeSpan<const int> readOnly(values, 3);
    SafeSpan<int> empty;
    if (span.size() != 3 || span.data() != values || *readOnly.try_get(2) != 3 ||
        !empty.empty() || empty.try_get(0) || empty.contains(0))
        return 8;
    return Item::alive == 0 ? 0 : 9;
}
