#pragma once

enum class Mode
{
    WITHOUT_DEBOUNCE,
    WITH_DEBOUNCE,
    WITH_STATE_DEBOUNCE,
    WITH_POLLING_DEBOUNCE,
};

constexpr Mode MODE = Mode::WITH_POLLING_DEBOUNCE;