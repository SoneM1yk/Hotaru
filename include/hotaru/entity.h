#pragma once

namespace hotaru {

class Mesh;

class Entity
{
public:
    virtual void SetMesh(Mesh* mesh);
};

}