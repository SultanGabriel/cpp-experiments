Da, acum e momentul corect să-l scoatem din “totul trăiește în `GlobeView`” și să-l transformăm într-un mini **world visualization engine**.

În prezent `GlobeView` face cam prea multe: OpenGL init, mesh generation, texture loading, shader binding, camera logic, mouse input, day/night uniforms, render controls și scena în sine sunt toate într-o singură clasă. Asta a fost perfect ca proof of concept, dar pentru airports/waypoints/routes o să devină spaghetti premium. În codul actual, `GlobeView` conține deja camera orbit/horizon, shader setup, texturi Earth și slider-controlled sun/night/twilight logic într-un singur loc. 

Strategia ar trebui să fie:

```md
Goal:
Turn GlobeView from "one big widget that renders Earth"
into "a render viewport that owns a scene".

Architecture direction:
GlobeView
  = OpenGL widget + render loop + input forwarding

GlobeScene
  = owns all renderable world objects

GlobeCamera
  = orbit / zoom / horizon / local yaw logic

EarthRenderer
  = sphere mesh + earth textures + earth shader

MarkerLayer
  = airports, waypoints, cities, selected points

RouteLayer
  = great-circle lines, flight paths, legs

Overlay/UI Layer
  = labels, hover, selection, debug info
```

The first important split:

```cpp
GlobeView
```

should become mostly the **viewport/controller**:

```cpp
class GlobeView : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core {
public:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    GlobeCamera m_camera;
    GlobeScene m_scene;
};
```

Then the camera logic goes out:

```cpp
class GlobeCamera {
public:
    void orbit(float dx, float dy);
    void zoom(float steps);
    void horizonLook(float dx, float dy);

    QVector3D position() const;
    QMatrix4x4 viewMatrix() const;
    QMatrix4x4 projectionMatrix(float aspect) const;

private:
    float m_yaw = 0.0f;
    float m_pitch = 0.0f;
    float m_distance = 3.0f;

    float m_horizonLook = 0.0f;
    float m_cameraYawOffset = 0.0f;

    QVector3D m_target = QVector3D(0, 0, 0);
};
```

That alone cleans up 40–50% of the mental mess.

Then the Earth rendering becomes its own thing:

```cpp
class EarthRenderer {
public:
    void initialize();
    void render(const RenderContext& ctx);

    void setSunAngle(float degrees);
    void setNightStrength(float strength);
    void setTwilightSoftness(float softness);

private:
    void generateSphere(int stacks, int slices);
    void loadTextures(const EarthTextures& paths);

    QOpenGLShaderProgram* m_shader = nullptr;
    QOpenGLTexture* m_dayTex = nullptr;
    QOpenGLTexture* m_bumpTex = nullptr;
    QOpenGLTexture* m_specTex = nullptr;
    QOpenGLTexture* m_nightTex = nullptr;
};
```

`RenderContext` is the thing every renderer receives:

```cpp
struct RenderContext {
    QMatrix4x4 projection;
    QMatrix4x4 view;
    QMatrix4x4 model;
    QVector3D cameraPos;
    float timeSeconds = 0.0f;
};
```

Then you can add stuff cleanly:

```cpp
class MarkerLayer {
public:
    void addMarker(const GeoPoint& point);
    void initialize();
    void render(const RenderContext& ctx);

private:
    std::vector<GeoPoint> m_markers;
};
```

Where a waypoint/airport is just data:

```cpp
struct GeoPoint {
    QString id;
    QString name;

    double latitudeDeg;
    double longitudeDeg;
    double altitudeMeters = 0.0;

    QString type; // airport, waypoint, city, vor, ndb, custom
};
```

And you convert lat/lon to sphere position:

```cpp
QVector3D geoToSphere(double latDeg, double lonDeg, float radius = 1.01f)
{
    double lat = qDegreesToRadians(latDeg);
    double lon = qDegreesToRadians(lonDeg);

    float x = radius * qCos(lat) * qCos(lon);
    float y = radius * qSin(lat);
    float z = radius * qCos(lat) * qSin(lon);

    return QVector3D(x, y, z);
}
```

Important: because your Earth model currently has a fixed `model.rotate(-90.0f, 0, 1, 0)` startup rotation, we need to be careful that markers match the texture orientation. Either we apply the same model matrix to markers, or we remove the fake Earth rotation and fix the longitude alignment properly. Otherwise airports will be in the ocean and we’ll cry in Romanian.

The clean phase plan:

```md
Phase 1 — Refactor without changing visuals
- Extract GlobeCamera
- Extract EarthRenderer
- Keep output visually identical
- Keep current shaders and controls working

Phase 2 — Add render context + scene system
- Add RenderContext
- Add GlobeScene
- GlobeScene owns EarthRenderer first
- Later it owns MarkerLayer, RouteLayer, etc.

Phase 3 — Add Geo utils
- GeoPoint struct
- geoToSphere()
- optional sphereToGeo()
- test with 3 known points:
  - EDDF Frankfurt
  - EDDL Düsseldorf
  - JFK New York

Phase 4 — Add airport/waypoint markers
- simple GL points first
- then billboard sprites/icons
- then hover/select logic

Phase 5 — Add labels
- either QPainter overlay after OpenGL render
- or proper text rendering later
- start with QPainter because easier and good enough

Phase 6 — Add routes
- great-circle interpolation between two GeoPoints
- render as line strip slightly above Earth radius
- later animated flight path / arc / glow

Phase 7 — Data loading
- JSON/CSV airport dataset
- filter by zoom level
- only render visible/relevant markers
```

My recommendation: **do not start with fancy icons or text labels immediately**. First do boring but powerful architecture:

```md
1. Move camera logic out of GlobeView.
2. Move Earth rendering out of GlobeView.
3. Add GeoPoint + geoToSphere.
4. Render 3 hardcoded airport dots.
```

Once those 3 dots sit correctly on the globe, the whole system opens up. Then airports, waypoints, routes, selected object panel, search, live aircraft position — all becomes just layers.

The target mental model should be:

```md
GlobeView = window into the world
GlobeScene = what exists in the world
EarthRenderer = the planet
MarkerLayer = points on the planet
RouteLayer = lines over the planet
GlobeCamera = how the user looks at it
```

So yes: next smart move is **not adding more code into `GlobeView`**, but making `GlobeView` dumb again. Right now it is the god-object. We need to politely dethrone it before it becomes the Balkan NASA spaghetti engine.
