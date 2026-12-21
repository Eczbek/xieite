#include <xte/type_id.hpp>

static_assert(xte::type_id<int> == 0);
static_assert(xte::type_id<char> == 1);
static_assert(xte::type_id<void> == 2);
static_assert(xte::type_id<int> == 0);
