#include "tile_selector.h"

#include <QHash>
#include <QVector4D>

#include <algorithm>
#include <cmath>

namespace {

constexpr float kSphereRadius = 1.0f;
constexpr int kSampleColumns = 24;
constexpr int kSampleRows = 14;

quint64 requestId(const TileKey& key)
{
    return (static_cast<quint64>(key.layer) << 56)
        | (static_cast<quint64>(key.x) << 28)
        | static_cast<quint64>(key.y);
}

QVector3D unproject(
    const QMatrix4x4& inverseViewProjection,
    float ndcX,
    float ndcY,
    float ndcZ
)
{
    QVector4D point = inverseViewProjection * QVector4D(ndcX, ndcY, ndcZ, 1.0f);
    return point.toVector3DAffine();
}

} // namespace

QVector<TileRequest> TileSelector::select(
    const Input& input,
    const QVector<TileGrid>& grids
) const
{
    if (input.viewportSize.isEmpty()) {
        return {};
    }

    const float cameraDistance = input.cameraPosition.length();

    QVector<TileGrid> activeGrids;
    for (const TileGrid& grid : grids) {
        if (cameraDistance <= grid.activationDistance) {
            activeGrids.push_back(grid);
        }
    }

    if (activeGrids.isEmpty()) {
        return {};
    }

    const QMatrix4x4 inverseViewProjection =
        (input.projection * input.view).inverted();

    QHash<quint64, TileRequest> requests;

    for (int row = 0; row < kSampleRows; ++row) {
        for (int column = 0; column < kSampleColumns; ++column) {
            const float screenX =
                (static_cast<float>(column) + 0.5f) / kSampleColumns;
            const float screenY =
                (static_cast<float>(row) + 0.5f) / kSampleRows;

            const float ndcX = screenX * 2.0f - 1.0f;
            const float ndcY = 1.0f - screenY * 2.0f;

            const QVector3D farPoint =
                unproject(inverseViewProjection, ndcX, ndcY, 1.0f);

            const QVector3D direction =
                (farPoint - input.cameraPosition).normalized();

            QVector3D surfacePoint;
            if (!intersectUnitSphere(
                    input.cameraPosition,
                    direction,
                    surfacePoint)) {
                continue;
            }

            const float centerDistance =
                std::sqrt(ndcX * ndcX + ndcY * ndcY);

            const float priority = 1.0f - std::min(centerDistance, 1.0f);

            for (const TileGrid& grid : activeGrids) {
                const TileKey key = keyForSurfacePoint(surfacePoint, grid);
                const quint64 id = requestId(key);

                auto it = requests.find(id);
                if (it == requests.end() || priority > it->priority) {
                    requests.insert(id, TileRequest { key, priority });
                }
            }
        }
    }

    QVector<TileRequest> result = requests.values().toVector();

    std::sort(
        result.begin(),
        result.end(),
        [](const TileRequest& left, const TileRequest& right) {
            return left.priority > right.priority;
        }
    );

    return result;
}

bool TileSelector::intersectUnitSphere(
    const QVector3D& origin,
    const QVector3D& direction,
    QVector3D& hitPoint
)
{
    const float b = QVector3D::dotProduct(origin, direction);
    const float c = origin.lengthSquared() - kSphereRadius * kSphereRadius;
    const float discriminant = b * b - c;

    if (discriminant < 0.0f) {
        return false;
    }

    const float distance = -b - std::sqrt(discriminant);
    if (distance <= 0.0f) {
        return false;
    }

    hitPoint = origin + direction * distance;
    return true;
}

TileKey TileSelector::keyForSurfacePoint(
    const QVector3D& point,
    const TileGrid& grid
)
{
    const float longitude =
        std::atan2(point.z(), point.x());


float u = 1.0f - longitude / (2.0f * float(M_PI));
u -= std::floor(u);

const float v =
    std::acos(std::clamp(point.y(), -1.0f, 1.0f))
    / float(M_PI);


    const int x = std::clamp(
        static_cast<int>(u * grid.columns),
        0,
        grid.columns - 1
    );

    const int y = std::clamp(
        static_cast<int>(v * grid.rows),
        0,
        grid.rows - 1
    );

    return TileKey { grid.layer, x, y };
}
