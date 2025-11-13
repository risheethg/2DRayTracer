//
//  Vectors.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/10/25.
//

#pragma once

class RT_API Vector {
public:
    struct Vector2D {
        float x, y;
    };

    struct Wall {
        Vector2D start;
        Vector2D end;
    };

    struct SourceAgent {
        std::string name;
        Vector2D position;
    };

    // main data container
    struct SimulationScene {
        std::string name;
        Vector2D ListenerPosition;
        std::vector<Wall> walls;
        std::vector<SourceAgent> agents;
    };
};

