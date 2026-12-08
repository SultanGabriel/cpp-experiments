#pragma once


#include <QMatrix4x4>
#include <QSize>
#include <QVector>
#include <QVector3D>

#include "tile_types.h"

class TileSelector {
public:
    struct Input {
        QMatrix4x4 projection;
        QMatrix4x4 view;
        QVector3D cameraPosition;
        QSize viewportSize;
    };

    QVector<TileRequest> select(
        const Input& input,
        const QVector<TileGrid>& grids
    ) const;

private:
    static bool intersectUnitSphere(
        const QVector3D& origin,
        const QVector3D& direction,
        QVector3D& hitPoint
    );

    static TileKey keyForSurfacePoint(
        const QVector3D& point,
        const TileGrid& grid
    );
};
