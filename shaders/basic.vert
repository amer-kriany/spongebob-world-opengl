#version 330 core
layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 viewProj;
uniform float time;
uniform float waves;   // 0 = still, more = wavier

out vec3 worldPos;

void main() {
    vec4 p = model * vec4(aPos, 1.0);
    p.y += waves * sin(p.x * 0.4 + time) * cos(p.z * 0.3 + time);
    worldPos = p.xyz;
    gl_Position = viewProj * p;
}
