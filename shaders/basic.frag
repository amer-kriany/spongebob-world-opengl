#version 330 core
in vec3 worldPos;
out vec4 result;

uniform vec3 color;
uniform float alpha;
uniform vec3 cameraPos;
uniform sampler2D tex;
uniform int useTex;          // 0 = plain color, 1 = use the texture
uniform vec3 lightPos[3];    // 2 lamp posts + the submarine lamp

const vec3 lightColor[3] = vec3[3](vec3(1.0, 0.9, 0.6), vec3(1.0, 0.9, 0.6), vec3(1.0, 0.8, 0.4));

void main() {
    vec3 normal = normalize(cross(dFdx(worldPos), dFdy(worldPos)));

    // 1. base color (with texture if asked)
    vec3 base = color;
    if (useTex == 1) {
        vec2 uv;                                    // pick the flat side to paint from
        if (abs(normal.y) > 0.7)                uv = worldPos.xz;
        else if (abs(normal.x) > abs(normal.z)) uv = worldPos.zy;
        else                                    uv = worldPos.xy;
        base *= texture(tex, uv * 0.25).rgb;
    }

    // 2. sun from above + a bit of ambient
    float light = 0.35 + 0.4 * abs(dot(normal, normalize(vec3(0.4, 1.0, 0.3))));

    // 3. lamps: closer = brighter
    vec3 lamps = vec3(0.0);
    for (int i = 0; i < 3; i++) {
        vec3 toLight = lightPos[i] - worldPos;
        float d = length(toLight);
        lamps += lightColor[i] * abs(dot(normal, toLight / d)) / (1.0 + 0.02 * d * d);
    }

    // 4. far things fade into blue water
    float fog = clamp(distance(worldPos, cameraPos) / 60.0, 0.0, 1.0);
    result = vec4(mix(base * (light + lamps), vec3(0.0, 0.3, 0.5), fog), alpha);
}
