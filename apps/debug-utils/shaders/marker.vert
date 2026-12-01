#version 330 core

// One shared quad corner:
// (-1,-1), (1,-1), (-1,1), (1,1)
layout(location = 0) in vec2 aQuadPos;

// Per-marker instance data
layout(location = 1) in vec3 aInstancePos;
layout(location = 2) in float aInstanceSize;
layout(location = 3) in vec4 aInstanceColor;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

uniform vec3 cameraRight;
uniform vec3 cameraUp;

out vec4 vColor;
out vec2 vQuadPos;

void main()
{
    vec3 worldCenter = vec3(model * vec4(aInstancePos, 1.0));

    vec3 billboardOffset =
        cameraRight * aQuadPos.x * aInstanceSize +
        cameraUp    * aQuadPos.y * aInstanceSize;

    vec3 worldPos = worldCenter + billboardOffset;

    gl_Position = projection * view * vec4(worldPos, 1.0);

    vColor = aInstanceColor;
    vQuadPos = aQuadPos;
}