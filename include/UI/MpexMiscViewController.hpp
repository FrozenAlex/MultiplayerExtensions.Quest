#pragma once

#include "System/Object.hpp"
#include "custom-types/macros.hpp"
#include "bsml/macros.hpp"
#include "HMUI/ViewController.hpp"

DECLARE_CLASS_CODEGEN(MultiplayerExtensions::UI, MpexMiscViewController, HMUI::ViewController) {
    DECLARE_OVERRIDE_METHOD_MATCH(void, DidActivate, &::HMUI::ViewController::DidActivate, bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling);

    DECLARE_BSML_PROPERTY(bool, disablePlayerColors);
    DECLARE_BSML_PROPERTY(bool, disablePlatformMovement);
    DECLARE_CTOR(ctor);
};
