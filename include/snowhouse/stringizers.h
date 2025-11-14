//          Copyright Joakim Karlsson & Kim Gräsman 2010-2012.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef SNOWHOUSE_STRINGIZERS_H
#define SNOWHOUSE_STRINGIZERS_H

#include "stringize.h"

namespace snowhouse
{
  namespace detail
  {
    template<typename Container>
    struct SequentialContainerStringizer
    {
      static std::string
      ToString(const Container& cont)
      {
        std::ostringstream stm;
        using Iterator = typename Container::const_iterator;

        stm << "[ ";
        for (Iterator it = cont.begin(); it != cont.end();)
        {
          stm << snowhouse::Stringize(*it);

          if (++it != cont.end())
          {
            stm << ", ";
          }
        }
        stm << " ]";
        return stm.str();
      }
    };
  }

  namespace typing
  {
    template<typename T>
    struct is_const_iterable
    {
      template<typename CLASS>
      static yes compile_time_check_const_iterator(typename CLASS::const_iterator*);

      template<typename>
      static no compile_time_check_const_iterator(...);

      static const bool value = sizeof(compile_time_check_const_iterator<T>(nullptr)) == sizeof(yes);
    };

    template<typename T>
    using begin_return_type = decltype(std::declval<const T>().begin());
    template<typename T, typename ITERATOR>
    std::is_same<begin_return_type<T>, ITERATOR> compile_time_check_begin(begin_return_type<T>*);
    template<typename T, typename ITERATOR>
    std::false_type compile_time_check_begin(T*);

    template<typename T>
    using end_return_type = decltype(std::declval<const T>().end());
    template<typename T, typename ITERATOR>
    std::is_same<end_return_type<T>, ITERATOR> compile_time_check_end(end_return_type<T>*);
    template<typename T, typename ITERATOR>
    std::false_type compile_time_check_end(T*);

    template<typename T, bool = is_const_iterable<T>::value>
    struct is_container
    {
      using Iterator = typename T::const_iterator;

      static const bool has_begin = decltype(compile_time_check_begin<T, Iterator>(nullptr))::value;
      static const bool has_end = decltype(compile_time_check_end<T, Iterator>(nullptr))::value;

      static const bool value = has_begin && has_end;
    };

    template<typename T>
    struct is_container<T, false>
    {
      static const bool value = false;
    };

    template<>
    struct is_container<std::string>
    {
      static const bool value = false;
    };

    template<bool, typename = yes>
    struct enable_if
    {
    };

    template<typename TRUE_TYPE>
    struct enable_if<true, TRUE_TYPE>
    {
      using type = TRUE_TYPE;
    };
  }

  template<typename T>
  struct Stringizer<T,
      typename typing::enable_if<typing::is_container<T>::value>::type>
      : detail::SequentialContainerStringizer<T>
  {
  };
}

#endif
