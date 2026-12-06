/*
 * Copyright 2025-2026 Wissem Chiha
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "SimulinkAnnotationLayout.h"
#include "Rectangle.h"
#include "Color.h"

namespace slxio
{
    SimulinkAnnotationLayout::SimulinkAnnotationLayout(Rectangle& position,
                                                       Color& foregroundColor,
                                                       Color& backgroundColor,
                                                       bool borderVisible)
        : m_borderVisible(borderVisible),
          RectangleLayoutBase(position, foregroundColor, backgroundColor)
    {
    }

    std::string SimulinkAnnotationLayout::GetHorizontalAlignment() const
    {
        return m_horizontalAlignment;
    }

    void SimulinkAnnotationLayout::SetHorizontalAlignment(const std::string& alignment)
    {
        m_horizontalAlignment = alignment;
    }

    std::string SimulinkAnnotationLayout::GetVerticalAlignment() const
    {
        return m_verticalAlignment;
    }

    void SimulinkAnnotationLayout::SetVerticalAlignment(const std::string& alignment)
    {
        m_verticalAlignment = alignment;
    }

    bool SimulinkAnnotationLayout::IsDropShadow() const
    {
        return m_dropShadow;
    }

    void SimulinkAnnotationLayout::SetDropShadow(bool dropShadow)
    {
        m_dropShadow = dropShadow;
    }

}; // namespace slxio