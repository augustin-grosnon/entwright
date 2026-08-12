#pragma once

#include "ECS/Core/Error.hpp"

#include <cassert>
#include <optional>
#include <utility>
#include <variant>


namespace ECS
{


template<typename T, Error E>
class Result
{
public:

    static auto success(
        T value
    ) -> Result
    {
        return Result(
            std::in_place_index<0>,
            std::move(value)
        );
    }


    static auto failure(
        E error
    ) -> Result
    {
        return Result(
            std::in_place_index<1>,
            std::move(error)
        );
    }


    [[nodiscard]]
    auto hasValue() const
        -> bool
    {
        return value_.index() == 0;
    }


    [[nodiscard]]
    explicit operator bool() const
    {
        return hasValue();
    }


    [[nodiscard]]
    auto value()
        -> T&
    {
        assert(
            hasValue()
            &&
            "Result does not contain a value"
        );


        return std::get<0>(
            value_
        );
    }


    [[nodiscard]]
    auto value() const
        -> const T&
    {
        assert(
            hasValue()
            &&
            "Result does not contain a value"
        );


        return std::get<0>(
            value_
        );
    }


    [[nodiscard]]
    auto error()
        -> E&
    {
        assert(
            !hasValue()
            &&
            "Result does not contain an error"
        );


        return std::get<1>(
            value_
        );
    }


    [[nodiscard]]
    auto error() const
        -> const E&
    {
        assert(
            !hasValue()
            &&
            "Result does not contain an error"
        );


        return std::get<1>(
            value_
        );
    }


private:

    template<typename... Args>
    explicit Result(
        std::in_place_index_t<0> /*unused*/,
        Args&&... args
    )
        :
        value_(
            std::in_place_index<0>,
            std::forward<Args>(args)...
        )
    {
    }


    template<typename... Args>
    explicit Result(
        std::in_place_index_t<1> /*unused*/,
        Args&&... args
    )
        :
        value_(
            std::in_place_index<1>,
            std::forward<Args>(args)...
        )
    {
    }


    std::variant<T, E> value_;
};


template<Error E>
class Result<void, E>
{
public:

    static auto success()
        -> Result
    {
        return Result(
            std::nullopt
        );
    }


    static auto failure(
        E error
    ) -> Result
    {
        return Result(
            std::move(error)
        );
    }


    [[nodiscard]]
    auto hasValue() const
        -> bool
    {
        return !error_.has_value();
    }


    [[nodiscard]]
    explicit operator bool() const
    {
        return hasValue();
    }


    [[nodiscard]]
    auto error()
        -> E&
    {
        assert(
            !hasValue()
            &&
            "Result does not contain an error"
        );


        return *error_;
    }


    [[nodiscard]]
    auto error() const
        -> const E&
    {
        assert(
            !hasValue()
            &&
            "Result does not contain an error"
        );


        return *error_;
    }


private:

    explicit Result(
        std::nullopt_t /*unused*/
    )
    {
    }


    explicit Result(
        E error
    )
        :
        error_(
            std::move(error)
        )
    {
    }


    std::optional<E> error_;
};


}
