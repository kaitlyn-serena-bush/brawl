#pragma once

// SO_ARRAY_LATE_BODIES (opt-in, see so/so_array.h): the inline bodies of the array bases, defined at the end of the unit
// that includes this header last. The original emits their weak copies with the end-of-unit batch.
#ifdef SO_ARRAY_LATE_BODIES
#include <so/so_array.h>

template <class T>
bool soArrayFixed<T>::isEmpty() const { return this->size() == 0; }
template <class T>
soArrayFixed<T>::~soArrayFixed() { }
template <class T>
soArrayContractible<T>::~soArrayContractible() { }
template <class T>
soArray<T>::~soArray() { }

template <class T, s32 C>
inline soArrayVector<T, C>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(*this, size, C);
}

#ifdef YK_STAGE_INLINE
template <class T, s32 C>
inline soArrayVector<T, C>::soArrayVector(s32 size, const T& element, s32)
    : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
    size = soArrayVectorCalculator::resize(*this, size, this->isEmpty(), this->isFull(), this->capacity(), this->getTopIndex(),
                                           this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}
#endif
#endif
