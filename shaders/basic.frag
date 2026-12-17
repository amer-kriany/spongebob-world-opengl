#version 330 core
in vec3 worldPos;
out vec4 result;

uniform vec3 color;
uniform float alpha;
uniform vec3 cameraPos;

void main() {
    // simple sun light so shapes are visible
    vec3 normal = normalize(cross(dFdx(worldPos), dFdy(worldPos)));
    float light = 0.5 + 0.5 * abs(dot(normal, normalize(vec3(0.4, 1.0, 0.3))));

    float fog = clamp(distance(worldPos, cameraPos) / 60.0, 0.0, 1.0);
    result = vec4(mix(color * light, vec3(0.0, 0.3, 0.5), fog), alpha);
}
