#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aTex;

out vec2 TexCoord;
out vec3 vNormal;
out vec3 vPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform sampler2D bumpTex;
uniform float bumpIntensity;

void main() {
    // Normal implicit pentru sferă unitate:
    vec3 normal = normalize(aPos);

    // Bump/fake displacement din bump map (doar radial)
    float bump = texture(bumpTex, aTex).r;
	vec3 displaced = aPos + normalize(aPos) * (bump - 0.5) * bumpIntensity;

    vNormal = mat3(model) * normal; // trimitem normalul transformat
    vPos = vec3(model * vec4(displaced, 1.0)); // worldspace pt. lumini
    TexCoord = aTex;

    gl_Position = projection * view * model * vec4(displaced, 1.0);
}
