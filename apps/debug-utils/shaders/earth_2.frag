#version 330 core

in vec2 TexCoord;
in vec3 vNormal;
in vec3 vPos;

out vec4 FragColor;

uniform sampler2D tex1;      // day texture
uniform sampler2D specTex;   // specular/ocean mask
uniform sampler2D nightTex;  // city lights

uniform vec3 lightDir;
uniform vec3 viewPos;

uniform float nightStrength;
uniform float twilightSoftness;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L = normalize(lightDir);
    vec3 V = normalize(viewPos - vPos);

    float ndotl = dot(N, L);

    // Smooth day/night boundary.
    // Bigger twilightSoftness = wider soft transition.
    float dayFactor = smoothstep(
        -twilightSoftness,
         twilightSoftness,
         ndotl
    );

    float nightFactor = 1.0 - dayFactor;

    vec3 dayColor = texture(tex1, TexCoord).rgb;
    vec3 nightColor = texture(nightTex, TexCoord).rgb;
    float specMask = texture(specTex, TexCoord).r;

    // Day lighting.
    // Ambient keeps day side from becoming too dead.
    vec3 litDay = dayColor * (0.18 + 0.95 * max(ndotl, 0.0));

    // Warm city lights.
    nightColor = pow(nightColor, vec3(1.35));
    nightColor *= vec3(1.0, 0.72, 0.38) * nightStrength;

    // Specular ocean highlight, only on day side.
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), 72.0);
    vec3 specularColor = vec3(0.65, 0.85, 1.0) * spec * specMask * dayFactor;

    // Final day/night mix.
    vec3 color = litDay * dayFactor
               + nightColor * nightFactor
               + specularColor;

    // Atmospheric rim.
    float rim = pow(1.0 - max(dot(N, V), 0.0), 3.0);
    color += rim * vec3(0.20, 0.38, 0.95) * 0.55;

    FragColor = vec4(color, 1.0);
}