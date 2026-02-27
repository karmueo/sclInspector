/**
 * @file InteractionStateMachine.cpp
 * @brief Implementation of InteractionStateMachine
 */

#include <InteractionStateMachine.h>

InteractionStateMachine::InteractionStateMachine()
    : currentMode_(InteractionMode::Navigate)
    , axisConstraint_(AxisConstraint::ViewPlane)
    , snapEnabled_(false)
    , snapStep_(0.5)
{
}

InteractionStateMachine::~InteractionStateMachine() = default;

InteractionMode InteractionStateMachine::GetCurrentMode() const
{
    return currentMode_;
}

bool InteractionStateMachine::SetMode(InteractionMode mode)
{
    if (currentMode_ == mode) {
        return false;  // No change
    }

    currentMode_ = mode;
    NotifyModeChanged(mode);
    return true;
}

bool InteractionStateMachine::IsInMode(InteractionMode mode) const
{
    return currentMode_ == mode;
}

void InteractionStateMachine::SetModeChangedCallback(ModeChangedCallback callback)
{
    callback_ = std::move(callback);
}

AxisConstraint InteractionStateMachine::GetAxisConstraint() const
{
    return axisConstraint_;
}

void InteractionStateMachine::SetAxisConstraint(AxisConstraint constraint)
{
    axisConstraint_ = constraint;
    moveOptions_.constraint = constraint;
}

bool InteractionStateMachine::IsSnapEnabled() const
{
    return snapEnabled_;
}

void InteractionStateMachine::SetSnapEnabled(bool enabled)
{
    snapEnabled_ = enabled;
    moveOptions_.snapEnabled = enabled;
}

double InteractionStateMachine::GetSnapStep() const
{
    return snapStep_;
}

void InteractionStateMachine::SetSnapStep(double step)
{
    snapStep_ = step;
    moveOptions_.snapStepMm = step;
}

MoveOptions InteractionStateMachine::GetMoveOptions() const
{
    return moveOptions_;
}

void InteractionStateMachine::SetMoveOptions(const MoveOptions& options)
{
    moveOptions_ = options;
    axisConstraint_ = options.constraint;
    snapEnabled_ = options.snapEnabled;
    snapStep_ = options.snapStepMm;
}

void InteractionStateMachine::NotifyModeChanged(InteractionMode mode)
{
    if (callback_) {
        callback_(mode);
    }
}
