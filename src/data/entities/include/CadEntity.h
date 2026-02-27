/**
 * @file CadEntity.h
 * @brief CAD entity class for storing imported CAD geometry
 */

#ifndef CAD_ENTITY_H
#define CAD_ENTITY_H

#include <string>
#include <TopoDS_Shape.hxx>
#include <Bnd_Box.hxx>

/**
 * @class CadEntity
 * @brief Represents a CAD geometry entity imported from STEP/IGES/STL
 *
 * This class stores the topological shape and metadata for imported CAD models.
 */
class CadEntity
{
public:
    /**
     * @brief Default constructor
     */
    CadEntity() = default;

    /**
     * @brief Constructor with shape
     * @param shape The OCCT topological shape
     */
    explicit CadEntity(const TopoDS_Shape& shape);

    /**
     * @brief Destructor
     */
    ~CadEntity() = default;

    /**
     * @brief Copy constructor
     */
    CadEntity(const CadEntity&) = default;

    /**
     * @brief Move constructor
     */
    CadEntity(CadEntity&&) = default;

    /**
     * @brief Copy assignment
     */
    CadEntity& operator=(const CadEntity&) = default;

    /**
     * @brief Move assignment
     */
    CadEntity& operator=(CadEntity&&) = default;

    /**
     * @brief Get the name of the CAD entity
     * @return The name string
     */
    std::string GetName() const;

    /**
     * @brief Set the name of the CAD entity
     * @param name The name to set
     */
    void SetName(const std::string& name);

    /**
     * @brief Get the topological shape
     * @return The OCCT shape
     */
    TopoDS_Shape GetShape() const;

    /**
     * @brief Set the topological shape
     * @param shape The OCCT shape to set
     */
    void SetShape(const TopoDS_Shape& shape);

    /**
     * @brief Get the bounding box
     * @return The bounding box
     */
    Bnd_Box GetBoundingBox() const;

    /**
     * @brief Set the bounding box
     * @param bbox The bounding box to set
     */
    void SetBoundingBox(const Bnd_Box& bbox);

private:
    std::string name_;          ///< Name of the CAD entity
    TopoDS_Shape shape_;       ///< OCCT topological shape
    Bnd_Box boundingBox_;      ///< Bounding box
};

#endif // CAD_ENTITY_H
