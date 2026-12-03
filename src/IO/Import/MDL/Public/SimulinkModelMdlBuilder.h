/*
 * Copyright 2025-2026 Wissem Chiha
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 */

#pragma once

#include "CommonPCH.h"
#include "ISimulinkBuilder.h"

namespace slxio
{
    class SimulinkModelMdlBuilder : public ISimulinkBuilder
    {
    public:
        SimulinkModelMdlBuilder() = default;
        ~SimulinkModelMdlBuilder() override = default;

        BuildResult Build(const IObject& input) override;
    };
} // namespace slxio