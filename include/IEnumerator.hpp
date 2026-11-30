#ifndef D1A9C003_8777_4B36_8955_D9BDD171A157
#define D1A9C003_8777_4B36_8955_D9BDD171A157
#ifndef IENUMERATOR_HPP
#define IENUMERATOR_HPP

template<typename T>
class IEnumerator {
public:
    virtual bool HasNext() const = 0;
    virtual const T& Next() = 0;

    virtual ~IEnumerator() = default;
};

#endif /* IENUMERATOR_HPP */


#endif /* D1A9C003_8777_4B36_8955_D9BDD171A157 */
