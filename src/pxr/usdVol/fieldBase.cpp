//
// Copyright 2016 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
#include <pxr/usdVol/fieldBase.h>
#include <pxr/usd/schemaRegistry.h>
#include <pxr/usd/typed.h>

#include <pxr/sdf/types.h>
#include <pxr/sdf/assetPath.h>

USDVOL_NAMESPACE_OPEN_SCOPE

// Register the schema with the TfType system.
TF_REGISTRY_FUNCTION(TfType)
{
    TfType::Define<UsdVolFieldBase,
        TfType::Bases< UsdVolVolumeFieldBase > >();
    
}

/* virtual */
UsdVolFieldBase::~UsdVolFieldBase()
{
}

/* static */
UsdVolFieldBase
UsdVolFieldBase::Get(const UsdStagePtr &stage, const SdfPath &path)
{
    if (!stage) {
        TF_CODING_ERROR("Invalid stage");
        return UsdVolFieldBase();
    }
    return UsdVolFieldBase(stage->GetPrimAtPath(path));
}


/* virtual */
UsdSchemaKind UsdVolFieldBase::_GetSchemaKind() const
{
    return UsdVolFieldBase::schemaKind;
}

/* static */
const TfType &
UsdVolFieldBase::_GetStaticTfType()
{
    static TfType tfType = TfType::Find<UsdVolFieldBase>();
    return tfType;
}

/* static */
bool 
UsdVolFieldBase::_IsTypedSchema()
{
    static bool isTyped = _GetStaticTfType().IsA<UsdTyped>();
    return isTyped;
}

/* virtual */
const TfType &
UsdVolFieldBase::_GetTfType() const
{
    return _GetStaticTfType();
}

/*static*/
const TfTokenVector&
UsdVolFieldBase::GetSchemaAttributeNames(bool includeInherited)
{
    static TfTokenVector localNames;
    static TfTokenVector allNames =
        UsdVolVolumeFieldBase::GetSchemaAttributeNames(true);

    if (includeInherited)
        return allNames;
    else
        return localNames;
}

USDVOL_NAMESPACE_CLOSE_SCOPE

// ===================================================================== //
// Feel free to add custom code below this line. It will be preserved by
// the code generator.
//
// Just remember to wrap code in the appropriate delimiters:
// 'USDVOL_NAMESPACE_OPEN_SCOPE', 'USDVOL_NAMESPACE_CLOSE_SCOPE'.
// ===================================================================== //
// --(BEGIN CUSTOM CODE)--
