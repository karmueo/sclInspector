/**
 * @file CadEntity.cpp
 * @brief Implementation of CadEntity class
 */

#include <CadEntity.h>

CadEntity::CadEntity(const TopoDS_Shape& shape)
    : shape_(shape)
{
}

std::string CadEntity::GetName() const
{
    return name_;
}

void CadEntity::SetName(const std::string& name)
{
    name_ = name;
}

TopoDS_Shape CadEntity::GetShape() const
{
    return shape_;
}

void CadEntity::SetShape(const TopoDS_Shape& shape)
{
    shape_ = shape;
}

Bnd_Box CadEntity::GetBoundingBox() const
{
    return boundingBox_;
}

void CadEntity::SetBoundingBox(const Bnd_Box& bbox)
{
    boundingBox_ = bbox;
}
