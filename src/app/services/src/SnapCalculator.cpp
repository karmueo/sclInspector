/**
 * @file SnapCalculator.cpp
 * @brief Implementation of SnapCalculator
 */

#include <SnapCalculator.h>

SnapCalculator::SnapCalculator()
    : step_(0.5)
    , enabled_(false)
{
}

void SnapCalculator::SetStep(double step)
{
    step_ = step;
}

double SnapCalculator::GetStep() const
{
    return step_;
}

void SnapCalculator::SetEnabled(bool enabled)
{
    enabled_ = enabled;
}

bool SnapCalculator::IsEnabled() const
{
    return enabled_;
}

double SnapCalculator::Snap(double value) const
{
    if (!enabled_ || step_ < 1e-10) {
        return value;
    }
    return std::round(value / step_) * step_;
}

Eigen::Vector3d SnapCalculator::Snap(const Eigen::Vector3d& vector) const
{
    return Eigen::Vector3d(
        Snap(vector.x()),
        Snap(vector.y()),
        Snap(vector.z())
    );
}

Eigen::Vector3d SnapCalculator::SnapDelta(
    const Eigen::Vector3d& current,
    const Eigen::Vector3d& delta) const
{
    if (!enabled_ || step_ < 1e-10) {
        return delta;
    }

    // Calculate target position
    Eigen::Vector3d target = current + delta;

    // Snap target to grid
    Eigen::Vector3d snappedTarget = Snap(target);

    // Delta becomes snapped target minus original position
    return snappedTarget - current;
}
