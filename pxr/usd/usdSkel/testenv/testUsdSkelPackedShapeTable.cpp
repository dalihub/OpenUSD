//
// Copyright 2017 Pixar
//
// Licensed under the Apache License, Version 2.0 (the "Apache License")
// with the following modification; you may not use this file except in
// compliance with the Apache License and the following modification to it:
// Section 6. Trademarks. is deleted and replaced with:
//
// 6. Trademarks. This License does not grant permission to use the trade
//    names, trademarks, service marks, or product names of the Licensor
//    and its affiliates, except as required to comply with Section 4(c) of
//    the License and to reproduce the content of the NOTICE file.
//
// You may obtain a copy of the Apache License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the Apache License with the above modification is
// distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
// KIND, either express or implied. See the Apache License for the specific
// language governing permissions and limitations under the Apache License.
//

#include "pxr/usd/usd/stage.h"
#include "pxr/usd/usdGeom/mesh.h"
#include "pxr/usd/usdSkel/bindingAPI.h"
#include "pxr/usd/usdSkel/blendShape.h"
#include "pxr/usd/usdSkel/blendShapeQuery.h"

PXR_NAMESPACE_USING_DIRECTIVE

int main()
{
    const auto stage = UsdStage::CreateInMemory();
    auto mesh = UsdGeomMesh::Define(stage, SdfPath("/Mesh"));
    auto binding = UsdSkelBindingAPI::Apply(mesh.GetPrim());
    auto shape = UsdSkelBlendShape::Define(stage, SdfPath("/Shape"));
    shape.CreatePointIndicesAttr().Set(VtIntArray{1, 3});
    shape.CreateOffsetsAttr().Set(
        VtVec3fArray{GfVec3f(1, 2, 3), GfVec3f(4, 5, 6)});
    binding.CreateBlendShapeTargetsRel().SetTargets({shape.GetPath()});

    // Packing uses the shape data even when mesh points are not authored.
    UsdSkelBlendShapeQuery query(binding);
    VtVec4fArray offsets;
    VtVec2iArray ranges;
    TF_AXIOM(query.ComputePackedShapeTable(&offsets, &ranges));
    TF_AXIOM(offsets.size() == 2 && ranges.size() == 4);
    TF_AXIOM(offsets[0] == GfVec4f(1, 2, 3, 1));
    TF_AXIOM(offsets[1] == GfVec4f(4, 5, 6, 1));
    TF_AXIOM(ranges[1] == GfVec2i(0, 1));
    TF_AXIOM(ranges[3] == GfVec2i(1, 2));
    // A later topology sample can contain the sparse point even when the
    // first sample does not. An explicitly smaller static mesh cannot.
    const auto points = mesh.CreatePointsAttr();
    points.Set(VtVec3fArray(2), 1.0);
    TF_AXIOM(!query.ComputePackedShapeTable(&offsets, &ranges));
    points.Set(VtVec3fArray(4), 2.0);
    TF_AXIOM(query.ComputePackedShapeTable(&offsets, &ranges));
    TF_AXIOM(offsets.size() == 2 && ranges.size() == 4);
    return 0;
}
