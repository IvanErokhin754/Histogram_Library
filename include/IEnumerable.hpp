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
