#pragma once

#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>

namespace dgm
{
    /**
     *  \brief Class representing time between frames
     *
     *  It stores difference of time between last two
     *  calls to reset.
     */
    class [[nodiscard]] Time final
    {
    public:
        /**
         *  Initializes time with some initial delta. Good when
         *  zero would cause issues on the first frame, or when
         *  some system needs to work on a fixed clock, or in
         *  unit tests.
         */
        explicit Time(const sf::Time& initial = sf::Time::Zero)
        {
            reset();
            elapsed = initial;
            deltaTime = initial.asSeconds();
        }

    public:
        /**
         *  \brief Get number of seconds between two last calls to reset
         *
         *  \return Float representation of seconds, 1.f = 1s
         */
        [[nodiscard]] constexpr float getDeltaTime() const noexcept
        {
            return deltaTime;
        }

        /**
         *  \brief Get time between last two calls to reset
         */
        [[nodiscard]] const sf::Time& getElapsed() const noexcept
        {
            return elapsed;
        }

        /**
         *  \brief Reset the clock and store time elapsed
         */
        void reset() noexcept
        {
            elapsed = clock.restart();
            deltaTime = elapsed.asSeconds();
        }

    private:
        sf::Clock clock;
        sf::Time elapsed = sf::Time::Zero;
        float deltaTime = 0.f;
    };
} // namespace dgm