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

#pragma once

#include "CommonPCH.h"
#include "SimulinkDataType.h"
#include "CoderInfo.h"
#include "IObject.h"

namespace slxio
{
    class SimulinkSignal final : public IObject
    {
    public:
        SimulinkSignal();
        ~SimulinkSignal() = default;

        SimulinkDataType GetDataType();
        void SetDataType(SimulinkDataType dataType);
        void SetDataType(const char* dataType);
        void SetComplexityType(const char* complexityType);
        void SetComplexityType(const std::string& complexityType);
        std::string GetComplexity() const;
        std::vector<uint16_t> GetDimensions() const;
        CoderInfo GetCoderInfo() const;
        std::string GetInitialValue() const;
        std::string GetDescription() const;
        std::string GetDimensionsMode() const;
        std::string GetUnit() const;
        std::vector<double> GetSampleTime() const;
        void SetRange(double min, double max);
        void SetInitialValue(const std::string& value);

    private:
        std::string m_initialValue;
        SimulinkDataType m_dataType;
        std::string m_description;
        std::string m_unit;
        std::string m_complexity = "real";
        std::string m_dimensionsMode;
        std::vector<uint16_t> m_dimensions;
        std::vector<double> m_sampleTime;
        double m_min;
        double m_max;
        CoderInfo m_coder;
    };

}; // namespace slxio
