//
// Created by sulta on 16/10/2026.
//

#ifndef SX_WORLD_SPHERE_WORKSPACE_IGAMEMODULE_H
#define SX_WORLD_SPHERE_WORKSPACE_IGAMEMODULE_H
#include <QString>

class sxGameEngine;

class IGameModule
{
public:
    virtual ~IGameModule() = default;


    virtual void attach(sxGameEngine& engine);
    virtual void initialize();

protected:
    sxGameEngine& engine();

private:
    sxGameEngine* engine_ = nullptr;

    virtual QString id() const = 0;

    // FIXME SX
};

#endif //SX_WORLD_SPHERE_WORKSPACE_IGAMEMODULE_H
