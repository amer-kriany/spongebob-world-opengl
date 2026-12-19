#version 330 core
in vec3 worldPos;
out vec4 result;

uniform vec3 color;
uniform float alpha;
uniform vec3 cameraPos;
uniform float time;
uniform sampler2D tex;
uniform int useTex;          // 0 = plain color, 1 = use the texture
uniform vec3 lightPos[3];    // 2 lamp posts + the submarine lamp

const vec3 lightColor[3] = vec3[3](vec3(1.0, 0.9, 0.6), vec3(1.0, 0.9, 0.6), vec3(1.0, 0.8, 0.4));
const float surfaceY = 12.0;

uniform int glow;           // 1 = draw as pure light (the sun)

void main() {
    if (glow == 1) { result = vec4(color, alpha); return; }
    vec3 normal = normalize(cross(dFdx(worldPos), dFdy(worldPos)));

    // 1. base color (with texture if asked)
    vec3 base = color;
    if (useTex == 1) {
        vec2 uv;
        if (abs(normal.y) > 0.7)                uv = worldPos.xz;
        else if (abs(normal.x) > abs(normal.z)) uv = worldPos.zy;
        else                                    uv = worldPos.xy;
        base *= texture(tex, uv * 0.25).rgb;
    }

    // 2. sun + ambient
    float light = 0.55 + 0.45 * abs(dot(normal, normalize(vec3(0.4, 1.0, 0.3))));

    // 3. lamps: closer = brighter
    vec3 lamps = vec3(0.0);
    for (int i = 0; i < 3; i++) {
        vec3 toLight = lightPos[i] - worldPos;
        float d = length(toLight);
        lamps += lightColor[i] * abs(dot(normal, toLight / d)) / (1.0 + 0.02 * d * d);
    }

    vec3 lit = base * (light + lamps);

    // 4. soft moving light ripples on flat floors under the water
    if (abs(normal.y) > 0.5 && worldPos.y < surfaceY) {
        float w = sin(worldPos.x * 1.3 + time) + sin(worldPos.z * 1.7 - time * 1.3);
        lit += base * pow(clamp(w / 4.0 + 0.5, 0.0, 1.0), 4.0) * 0.25;
    }

    // 5. fog: water color if the CAMERA is inside the ocean, thin haze if it is above
    float dist = distance(worldPos, cameraPos);
    bool underwater = cameraPos.y < surfaceY;
    vec3  fogColor  = underwater ? vec3(0.10, 0.45, 0.65) : vec3(0.25, 0.45, 0.60);
    float fog       = 1.0 - exp(-dist * (underwater ? 0.012 : 0.003));

    // seen from above: dim the scene, and the deeper something is, the more sea-blue it gets
    if (!underwater) {
        lit *= 0.7;
        float below = clamp((surfaceY - worldPos.y) * 0.08, 0.0, 0.85);
        lit = mix(lit, vec3(0.05, 0.25, 0.45), below);
    }

    result = vec4(mix(lit, fogColor, fog), alpha);
}
