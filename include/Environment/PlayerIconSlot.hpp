#pragma once

#include "beatsaber-hook/shared/types.hpp"

namespace MultiplayerExtensions::Environment {
    enum PlayerIconSlot {
        Platform
    };
}

template<>
struct i2c::type_check::no_arg_class<MultiplayerExtensions::Environment::PlayerIconSlot> {
    static inline Il2CppClass* get() {
        return i2c::class_of<int>();
    }
};
static_assert(sizeof(MultiplayerExtensions::Environment::PlayerIconSlot) == sizeof(int));

#include <fmt/core.h>

template <> struct fmt::formatter<::MultiplayerExtensions::Environment::PlayerIconSlot> : formatter<string_view> {
    // parse is inherited from formatter<string_view>.
    template <typename FormatContext>
    auto format(::MultiplayerExtensions::Environment::PlayerIconSlot c, FormatContext& ctx) const {
        switch (c) {
            case MultiplayerExtensions::Environment::PlayerIconSlot::Platform:
                return formatter<string_view>::format("Platform", ctx);;
        }
    }
};
