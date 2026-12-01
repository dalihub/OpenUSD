//
// Copyright 2023 Pixar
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
#ifndef PXR_USD_SDF_PARSER_DEPTH_H
#define PXR_USD_SDF_PARSER_DEPTH_H

#include "pxr/base/tf/pxrPEGTL/pegtl.h"
#include "pxr/base/tf/scoped.h"

PXR_NAMESPACE_OPEN_SCOPE

template <class Rule>
struct Sdf_NestedRule : Rule
{
    template <tao::TAO_PEGTL_NAMESPACE::apply_mode A,
              tao::TAO_PEGTL_NAMESPACE::rewind_mode M,
              template <typename...> class Action,
              template <typename...> class Control, class Input, class... States>
    static bool match(Input &in, States&&... states)
    {
        if (_depth >= 128) {
            throw tao::TAO_PEGTL_NAMESPACE::parse_error(
                "Maximum expression nesting exceeded", in);
        }
        TfScopedVar<unsigned> scope(_depth, _depth + 1);
        return Control<Rule>::template match<A, M, Action, Control>(in, states...);
    }
private:
    inline static thread_local unsigned _depth = 0;
};

PXR_NAMESPACE_CLOSE_SCOPE

#endif
