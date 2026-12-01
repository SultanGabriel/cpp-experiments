#version 330 core

uniform float bumpIntensity;
out vec4 FragColor;
void main() {
    FragColor = vec4(bumpIntensity / 1000.0, 0, 0, 1);
}
