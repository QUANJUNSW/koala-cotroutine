#ifndef KOALA_COROUTINE_CORE_AUX_HPP
#define KOALA_COROUTINE_CORE_AUX_HPP

#include <type_traits>
#include <utility>

namespace koala::co::util
{
    template<typename U, typename T>
    auto &&forward_like(T &&t) noexcept
    {
        static_assert(std::is_reference_v<U>, "First template argument must be a reference");

        constexpr bool IS_CONST = std::is_const_v<std::remove_reference_t<U>>;

        if constexpr (std::is_lvalue_reference_v<U>)
        {
            if constexpr (IS_CONST)
            {
                return std::as_const(t);
            }
            else
            {
                return static_cast<T &>(t);
            }
        }
        else
        {
            if constexpr (IS_CONST)
            {
                return std::move(std::as_const(t));
            }
            else
            {
                return std::move(t);
            }
        }
    }

}// namespace koala::co::util

#endif
