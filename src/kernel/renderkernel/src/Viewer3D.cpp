/**
 * @file Viewer3D.cpp
 * @brief Implementation of Viewer3D class
 */

#include <Viewer3D.h>
#include <CadEntity.h>
#include <PointCloudEntity.h>

#include <TopoDS.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Shell.hxx>
#include <TopoDS_Solid.hxx>
#include <TopoDS_CompSolid.hxx>
#include <TopoDS_Compound.hxx>
#include <TopoDS_Iterator.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <BRep_Tool.hxx>
#include <Poly_Triangulation.hxx>
#include <TopLoc_Location.hxx>

#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkCellArray.h>
#include <vtkPoints.h>
#include <vtkPolyData.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkMatrix4x4.h>
#include <vtkAxesActor.h>
#include <vtkTextProperty.h>
#include <vtkCaptionActor2D.h>

#include <iostream>

Viewer3D::Viewer3D()
{
    renderer_ = vtkSmartPointer<vtkRenderer>::New();
    renderer_->SetBackground(0.1, 0.1, 0.1);  // Dark gray background

    // Create a render window
    renderWindow_ = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    renderWindow_->AddRenderer(renderer_);
    renderWindow_->SetSize(800, 600);
    renderWindow_->SetPosition(100, 100);
    renderWindow_->SetWindowName("sclInspector 3D Viewer");

    // Create axes actor
    axesActor_ = vtkSmartPointer<vtkAxesActor>::New();
    axesActor_->SetTotalLength(50.0, 50.0, 50.0);  // Length of X, Y, Z axes
    axesActor_->SetAxisLabels(1);  // Show labels

    // Position axes in bottom-right corner of viewport
    // Viewport coordinates: (0,0) is bottom-left, (1,1) is top-right
    double viewportPos[3] = {0.95, 0.05, 0.0};  // x, y, z
    axesActor_->SetPosition(viewportPos);

    // Set picker to make sure it doesn't interfere with objects
    axesActor_->PickableOff();

    renderer_->AddActor(axesActor_);
}

Viewer3D::~Viewer3D() = default;

bool Viewer3D::RenderCadEntity(const CadEntity& entity)
{
    try {
        auto polydata = ConvertShapeToPolyData(entity);
        if (!polydata || polydata->GetNumberOfPoints() == 0) {
            std::cerr << "No points in polydata" << std::endl;
            return false;
        }

        auto actor = CreateActorFromPolyData(polydata);

        // Generate entity ID based on pointer
        std::string entityId = "entity-" + std::to_string(reinterpret_cast<uint64_t>(actor.GetPointer()));
        actorMap_[entityId] = actor.GetPointer();

        actors_.push_back(actor);
        renderer_->AddActor(actor);

        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error rendering CAD entity: " << e.what() << std::endl;
        return false;
    }
}

bool Viewer3D::RenderPointCloud(const PointCloudEntity& entity)
{
    try {
        auto polydata = ConvertPointCloudToPolyData(entity);
        if (!polydata) {
            return false;
        }

        auto actor = CreateActorFromPolyData(polydata);
        // Point cloud styling
        actor->GetProperty()->SetPointSize(2);
        actor->GetProperty()->SetColor(0.0, 1.0, 0.0);  // Green points
        actor->GetProperty()->SetRepresentationToPoints();

        // Generate entity ID based on pointer
        std::string entityId = "entity-" + std::to_string(reinterpret_cast<uint64_t>(actor.GetPointer()));
        actorMap_[entityId] = actor.GetPointer();

        actors_.push_back(actor);
        renderer_->AddActor(actor);

        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error rendering point cloud: " << e.what() << std::endl;
        return false;
    }
}

vtkSmartPointer<vtkRenderer> Viewer3D::GetRenderer() const
{
    return renderer_;
}

vtkSmartPointer<vtkGenericOpenGLRenderWindow> Viewer3D::GetRenderWindow() const
{
    return renderWindow_;
}

void Viewer3D::Clear()
{
    for (auto& actor : actors_) {
        renderer_->RemoveActor(actor);
    }
    actors_.clear();
    actorMap_.clear();
}

void Viewer3D::ResetCamera()
{
    renderer_->ResetCamera();
}

void Viewer3D::SetBackground(double r, double g, double b)
{
    renderer_->SetBackground(r, g, b);
}

void Viewer3D::SetWireframe(bool wireframe)
{
    wireframeMode_ = wireframe;
    for (auto& actor : actors_) {
        if (wireframe) {
            actor->GetProperty()->SetRepresentationToWireframe();
        } else {
            actor->GetProperty()->SetRepresentationToSurface();
        }
    }
}

int Viewer3D::GetActorCount() const
{
    return static_cast<int>(actors_.size());
}

void Viewer3D::UpdateActorTransform(vtkActor* actor, const Eigen::Matrix4d& transform)
{
    if (!actor) {
        return;
    }

    // Convert Eigen matrix to VTK matrix
    vtkSmartPointer<vtkMatrix4x4> vtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            vtkMatrix->SetElement(i, j, transform(i, j));
        }
    }

    actor->SetUserMatrix(vtkMatrix);
    renderWindow_->Render();
}

vtkActor* Viewer3D::GetActorById(const std::string& entityId) const
{
    auto it = actorMap_.find(entityId);
    if (it != actorMap_.end()) {
        return it->second;
    }
    return nullptr;
}

void Viewer3D::SetAxesVisible(bool visible)
{
    axesVisible_ = visible;
    if (axesActor_) {
        axesActor_->SetVisibility(visible ? 1 : 0);
        renderWindow_->Render();
    }
}

bool Viewer3D::IsAxesVisible() const
{
    return axesVisible_;
}

// Helper function to recursively iterate through shape and extract faces
void IterateShapes(const TopoDS_Shape& shape,
                   vtkSmartPointer<vtkPoints>& vtkPoints,
                   vtkSmartPointer<vtkCellArray>& vtkCells)
{
    if (shape.ShapeType() == TopAbs_FACE) {
        const TopoDS_Face& topoFace = TopoDS::Face(shape);
        TopLoc_Location location;
        Handle(Poly_Triangulation) triangulation = BRep_Tool::Triangulation(topoFace, location);

        if (triangulation.IsNull()) {
            return;
        }

        int nNodes = triangulation->NbNodes();
        if (nNodes <= 0) {
            return;
        }

        // Add points
        int startPointId = vtkPoints->GetNumberOfPoints();
        for (int i = 1; i <= nNodes; i++) {
            gp_Pnt p = triangulation->Node(i);
            if (!location.IsIdentity()) {
                p = p.Transformed(location.Transformation());
            }
            vtkPoints->InsertNextPoint(p.X(), p.Y(), p.Z());
        }

        // Add triangles
        int nTriangles = triangulation->NbTriangles();
        for (int i = 1; i <= nTriangles; i++) {
            Poly_Triangle tri = triangulation->Triangle(i);
            int n1, n2, n3;
            tri.Get(n1, n2, n3);

            vtkIdType pointIds[3] = {
                static_cast<vtkIdType>(startPointId + n1 - 1),
                static_cast<vtkIdType>(startPointId + n2 - 1),
                static_cast<vtkIdType>(startPointId + n3 - 1)
            };
            vtkCells->InsertNextCell(3, pointIds);
        }
    }
    else if (shape.ShapeType() == TopAbs_COMPOUND ||
             shape.ShapeType() == TopAbs_COMPSOLID ||
             shape.ShapeType() == TopAbs_SOLID ||
             shape.ShapeType() == TopAbs_SHELL ||
             shape.ShapeType() == TopAbs_WIRE) {
        TopoDS_Iterator it(shape);
        for (; it.More(); it.Next()) {
            IterateShapes(it.Value(), vtkPoints, vtkCells);
        }
    }
}

vtkSmartPointer<vtkPolyData> Viewer3D::ConvertShapeToPolyData(const CadEntity& entity)
{
    TopoDS_Shape shape = entity.GetShape();
    if (shape.IsNull()) {
        std::cerr << "Shape is null" << std::endl;
        return nullptr;
    }

    std::cout << "Shape type: " << shape.ShapeType() << std::endl;

    // Meshing parameters
    double linearDeflection = 0.1;
    double angularDeflection = 0.5;

    BRepMesh_IncrementalMesh mesher(shape, linearDeflection, Standard_True, angularDeflection);
    mesher.Perform();

    vtkSmartPointer<vtkPoints> vtkPointsPtr = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkCellArray> vtkCellsPtr = vtkSmartPointer<vtkCellArray>::New();

    IterateShapes(shape, vtkPointsPtr, vtkCellsPtr);

    if (vtkPointsPtr->GetNumberOfPoints() == 0) {
        std::cerr << "No points extracted from shape" << std::endl;
        return nullptr;
    }

    std::cout << "Extracted " << vtkPointsPtr->GetNumberOfPoints() << " points, "
              << vtkCellsPtr->GetNumberOfCells() << " cells" << std::endl;

    vtkSmartPointer<vtkPolyData> polydataPtr = vtkSmartPointer<vtkPolyData>::New();
    polydataPtr->SetPoints(vtkPointsPtr);
    polydataPtr->SetPolys(vtkCellsPtr);

    return polydataPtr;
}

vtkSmartPointer<vtkPolyData> Viewer3D::ConvertPointCloudToPolyData(const PointCloudEntity& entity)
{
    auto cloud = entity.GetCloud();
    if (!cloud || cloud->points.empty()) {
        return nullptr;
    }

    vtkSmartPointer<vtkPoints> vtkPointsPtr = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkCellArray> vtkCellsPtr = vtkSmartPointer<vtkCellArray>::New();

    for (const auto& point : cloud->points) {
        vtkIdType id = vtkPointsPtr->InsertNextPoint(point.x, point.y, point.z);
        vtkCellsPtr->InsertNextCell(1, &id);
    }

    vtkSmartPointer<vtkPolyData> polydataPtr = vtkSmartPointer<vtkPolyData>::New();
    polydataPtr->SetPoints(vtkPointsPtr);
    polydataPtr->SetVerts(vtkCellsPtr);

    return polydataPtr;
}

vtkSmartPointer<vtkActor> Viewer3D::CreateActorFromPolyData(vtkSmartPointer<vtkPolyData> polydata)
{
    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputData(polydata);
    mapper->Update();

    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);

    actor->GetProperty()->SetColor(0.8, 0.8, 0.8);
    actor->GetProperty()->SetSpecular(0.3);
    actor->GetProperty()->SetSpecularPower(20.0);
    actor->GetProperty()->SetAmbient(0.2);
    actor->GetProperty()->SetDiffuse(0.8);

    if (wireframeMode_) {
        actor->GetProperty()->SetRepresentationToWireframe();
    }

    return actor;
}
