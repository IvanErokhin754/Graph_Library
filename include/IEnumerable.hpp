#ifndef D5E9EAEE_3B02_443D_966A_070F6ADA388E
#define D5E9EAEE_3B02_443D_966A_070F6ADA388E
#ifndef F92A59DD_9EA1_4F33_AA33_18AD40872232
#define F92A59DD_9EA1_4F33_AA33_18AD40872232
#ifndef IENUMERABLE_HPP
#define IENUMERABLE_HPP

#include "IEnumerator.hpp"

template<typename T>
class IEnumerable {
public:
    virtual IEnumerator<T> *GetEnumerator() const = 0;
    virtual ~IEnumerable() = default;
};

#endif /* IENUMERABLE_HPP */


#endif /* F92A59DD_9EA1_4F33_AA33_18AD40872232 */


#endif /* D5E9EAEE_3B02_443D_966A_070F6ADA388E */
