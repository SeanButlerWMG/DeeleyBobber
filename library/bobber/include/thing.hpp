#pragma once

#include "vector.hpp"

namespace BOB {

    
    class Thing {
    public:
        Thing() = default;
        virtual ~Thing() = default;

        virtual const BOB::Vector3<float>& getPosition() = 0;
        virtual const BOB::Vector3<float>& getVelocity() = 0;

    };
}


