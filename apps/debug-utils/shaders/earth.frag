#version 330 core

in vec2 TexCoord;
in vec3 vNormal;
in vec3 vPos;
out vec4 FragColor;

uniform sampler2D tex1;      // Albedo/day color
uniform sampler2D specTex;   // Specular
uniform sampler2D nightTex;  // Night lights

uniform vec3 lightDir; // Ex: vec3(0,0,1)
uniform vec3 viewPos;  // Camera pos

void main() {
    vec3 normal = normalize(vNormal);
    vec3 color = texture(tex1, TexCoord).rgb;
    float night = texture(nightTex, TexCoord).r;
    float spec = texture(specTex, TexCoord).r;

    // Diffuse shading
    float diff = max(dot(normal, normalize(lightDir)), 0.0);

    // Night map (apare doar pe partea întunecată)
    float shadow = step(0.0, 0.1-diff); // harsh

    // Specular (blinn-phong)
    vec3 viewDir = normalize(viewPos - vPos);
    vec3 halfDir = normalize(normalize(lightDir) + viewDir);
    float specB = pow(max(dot(normal, halfDir), 0.0), 20.0) * spec;

    // Combină toate
    vec3 dayColor = color * diff + vec3(specB);
    dayColor = mix(dayColor, vec3(night), shadow*night);

    FragColor = vec4(dayColor, 1.0);
}
