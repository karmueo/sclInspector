/**
 * @file CadImporter.cpp
 * @brief Implementation of CAD file importers
 */

#include <CadImporter.h>
#include <STEPControl_Reader.hxx>
#include <IGESControl_Reader.hxx>
#include <StlAPI_Reader.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <TopoDS_Iterator.hxx>
#include <Bnd_Box.hxx>
#include <BRepBndLib.hxx>

#include <filesystem>
#include <algorithm>
#include <cctype>

namespace {

// Helper to convert string to lowercase
std::string ToLower(const std::string& str)
{
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

// Extract filename without extension from path
std::string ExtractBaseName(const std::string& filePath)
{
    std::filesystem::path path(filePath);
    std::string stem = path.stem().string();
    return stem;
}

// Compute bounding box for a shape
Bnd_Box ComputeBoundingBox(const TopoDS_Shape& shape)
{
    Bnd_Box bbox;
    bbox.SetVoid();
    BRepBndLib::Add(shape, bbox);
    return bbox;
}

} // anonymous namespace

// ==================== StepImporter ====================

CadEntity StepImporter::Import(const std::string& filePath)
{
    STEPControl_Reader reader;

    // Read the STEP file
    IFSelect_ReturnStatus status = reader.ReadFile(filePath.c_str());

    if (status != IFSelect_RetDone) {
        throw std::runtime_error("Failed to read STEP file: " + filePath);
    }

    // Transfer all roots to OpenCASCADE shapes
    reader.TransferRoots();

    // Get the shape
    TopoDS_Shape shape = reader.OneShape();
    if (shape.IsNull()) {
        throw std::runtime_error("No shape found in STEP file: " + filePath);
    }

    // Compute bounding box
    Bnd_Box bbox = ComputeBoundingBox(shape);

    // Create entity
    CadEntity entity(shape);
    entity.SetName(ExtractFileName(filePath));
    entity.SetBoundingBox(bbox);

    return entity;
}

bool StepImporter::SupportsFormat(const std::string& ext) const
{
    std::string lower = ToLower(ext);
    return lower == "step" || lower == "stp";
}

std::string StepImporter::ExtractFileName(const std::string& filePath) const
{
    return ExtractBaseName(filePath);
}

// ==================== IgesImporter ====================

CadEntity IgesImporter::Import(const std::string& filePath)
{
    IGESControl_Reader reader;

    // Read the IGES file
    int status = reader.ReadFile(filePath.c_str());

    if (status != IFSelect_RetDone) {
        throw std::runtime_error("Failed to read IGES file: " + filePath);
    }

    // Transfer to OpenCASCADE
    reader.TransferRoots();

    // Get the shape
    TopoDS_Shape shape = reader.OneShape();
    if (shape.IsNull()) {
        throw std::runtime_error("No shape found in IGES file: " + filePath);
    }

    // Compute bounding box
    Bnd_Box bbox = ComputeBoundingBox(shape);

    // Create entity
    CadEntity entity(shape);
    entity.SetName(ExtractFileName(filePath));
    entity.SetBoundingBox(bbox);

    return entity;
}

bool IgesImporter::SupportsFormat(const std::string& ext) const
{
    std::string lower = ToLower(ext);
    return lower == "iges" || lower == "igs";
}

std::string IgesImporter::ExtractFileName(const std::string& filePath) const
{
    return ExtractBaseName(filePath);
}

// ==================== StlCadImporter ====================

CadEntity StlCadImporter::Import(const std::string& filePath)
{
    StlAPI_Reader reader;
    TopoDS_Shape shape;

    // Read STL file
    if (!reader.Read(shape, filePath.c_str())) {
        throw std::runtime_error("Failed to read STL file: " + filePath);
    }

    if (shape.IsNull()) {
        throw std::runtime_error("No shape found in STL file: " + filePath);
    }

    // Compute bounding box
    Bnd_Box bbox = ComputeBoundingBox(shape);

    // Create entity
    CadEntity entity(shape);
    entity.SetName(ExtractFileName(filePath));
    entity.SetBoundingBox(bbox);

    return entity;
}

bool StlCadImporter::SupportsFormat(const std::string& ext) const
{
    std::string lower = ToLower(ext);
    return lower == "stl";
}

std::string StlCadImporter::ExtractFileName(const std::string& filePath) const
{
    return ExtractBaseName(filePath);
}

// ==================== CadImporterFactory ====================

std::unique_ptr<ICadImporter> CadImporterFactory::CreateImporter(const std::string& ext)
{
    std::string lower = ToLower(ext);

    if (lower == "step" || lower == "stp") {
        return std::make_unique<StepImporter>();
    }
    else if (lower == "iges" || lower == "igs") {
        return std::make_unique<IgesImporter>();
    }
    else if (lower == "stl") {
        return std::make_unique<StlCadImporter>();
    }

    return nullptr;
}
