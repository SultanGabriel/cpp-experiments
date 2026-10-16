#version 330 core

in vec4 vColor;
in vec2 vQuadPos;

out vec4 FragColor;

void main()
{
    // Turn quad into a soft circle.
    float dist = length(vQuadPos);

    if (dist > 1.0)
        discard;

    float alpha = 1.0 - smoothstep(0.75, 1.0, dist);

    FragColor = vec4(vColor.rgb, vColor.a * alpha);
}