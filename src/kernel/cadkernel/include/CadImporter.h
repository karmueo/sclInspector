/**
 * @file CadImporter.h
 * @brief CAD file importers for STEP, IGES, and STL formats
 */

#ifndef CAD_IMPORTER_H
#define CAD_IMPORTER_H

#include <string>
#include <memory>
#include <TopoDS_Shape.hxx>
#include <Bnd_Box.hxx>
#include <CadEntity.h>

/**
 * @class ICadImporter
 * @brief Interface for CAD file importers
 */
class ICadImporter
{
public:
    virtual ~ICadImporter() = default;

    /**
     * @brief Import a CAD file
     * @param filePath Path to the CAD file
     * @return CadEntity containing the imported geometry
     * @throws std::runtime_error if import fails
     */
    virtual CadEntity Import(const std::string& filePath) = 0;

    /**
     * @brief Check if this importer supports a file format
     * @param ext File extension (without dot)
     * @return true if the format is supported
     */
    virtual bool SupportsFormat(const std::string& ext) const = 0;
};

/**
 * @class StepImporter
 * @brief Importer for STEP files (AP203, AP214, AP242)
 */
class StepImporter : public ICadImporter
{
public:
    StepImporter() = default;
    ~StepImporter() override = default;

    CadEntity Import(const std::string& filePath) override;
    bool SupportsFormat(const std::string& ext) const override;

private:
    std::string ExtractFileName(const std::string& filePath) const;
};

/**
 * @class IgesImporter
 * @brief Importer for IGES files
 */
class IgesImporter : public ICadImporter
{
public:
    IgesImporter() = default;
    ~IgesImporter() override = default;

    CadEntity Import(const std::string& filePath) override;
    bool SupportsFormat(const std::string& ext) const override;

private:
    std::string ExtractFileName(const std::string& filePath) const;
};

/**
 * @class StlCadImporter
 * @brief Importer for STL files (CAD/mesh mode)
 */
class StlCadImporter : public ICadImporter
{
public:
    StlCadImporter() = default;
    ~StlCadImporter() override = default;

    CadEntity Import(const std::string& filePath) override;
    bool SupportsFormat(const std::string& ext) const override;

private:
    std::string ExtractFileName(const std::string& filePath) const;
};

/**
 * @class CadImporterFactory
 * @brief Factory for creating CAD importers based on file extension
 */
class CadImporterFactory
{
public:
    /**
     * @brief Create an importer for the given file extension
     * @param ext File extension (without dot)
     * @return Unique pointer to the importer, or nullptr if not supported
     */
    static std::unique_ptr<ICadImporter> CreateImporter(const std::string& ext);
};

#endif // CAD_IMPORTER_H
