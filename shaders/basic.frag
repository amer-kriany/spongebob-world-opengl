#version 330 core
in vec3 worldPos;
in vec3 localPos;
out vec4 result;

uniform vec3 color;
uniform float alpha;
uniform vec3 cameraPos;
uniform float time;
uniform sampler2D tex;
uniform int useTex;          // 0 = plain color, 1 = use the texture
uniform int useLocalTex;     // 1 = project the texture in the moving object's local space
uniform vec3 lightPos[3];    // 2 lamp posts + the submarine lamp
uniform vec3 parkLightPos[12];
uniform float specularStrength;
uniform float shininess;

const vec3 lightColor[3] = vec3[3](vec3(1.0, 0.9, 0.6), vec3(1.0, 0.9, 0.6), vec3(1.0, 0.8, 0.4));
uniform float surfaceY;

uniform int glow;           // 1 = draw as pure light (the sun)

void main() {
    if (glow == 1) { result = vec4(color, alpha); return; }
    vec3 normal = normalize(cross(dFdx(worldPos), dFdy(worldPos)));
    vec3 viewDir = normalize(cameraPos - worldPos);
    if (dot(normal, viewDir) < 0.0) normal = -normal;

    // 1. base color (with texture if asked)
    vec3 base = color;
    if (useTex == 1) {
        vec2 uv;
        vec3 texturePos = useLocalTex == 1 ? localPos : worldPos;
        if (abs(normal.y) > 0.7)                uv = texturePos.xz;
        else if (abs(normal.x) > abs(normal.z)) uv = texturePos.zy;
        else                                    uv = texturePos.xy;
        base *= texture(tex, uv * 0.25).rgb;
    }

    // 2. sun + ambient
    vec3 sunDir = normalize(vec3(0.4, 1.0, 0.3));
    float light = 0.55 + 0.45 * abs(dot(normal, sunDir));
    float specular = specularStrength *
        pow(max(dot(reflect(-sunDir, normal), viewDir), 0.0), shininess);

    // 3. lamps: closer = brighter
    vec3 lamps = vec3(0.0);
    for (int i = 0; i < 3; i++) {
        vec3 toLight = lightPos[i] - worldPos;
        float d = length(toLight);
        vec3 lightDir = toLight / d;
        float attenuation = 1.0 + 0.02 * d * d;
        lamps += lightColor[i] * abs(dot(normal, lightDir)) / attenuation;
        specular += specularStrength *
            pow(max(dot(reflect(-lightDir, normal), viewDir), 0.0), shininess) / attenuation;
    }
    for (int i = 0; i < 12; i++) {
        vec3 toLight = parkLightPos[i] - worldPos;
        float d = length(toLight);
        vec3 lightDir = toLight / d;
        bool entranceLight = i >= 8 && i < 10;
        bool boothLight = i >= 10;
        float attenuation = 1.0 + (entranceLight ? 0.015 : 0.10) * d * d;
        float intensity = entranceLight ? 2.5 : (boothLight ? 0.12 : 1.8);
        vec3 tint = entranceLight ? vec3(1.0, 0.86, 0.66) :
                    (boothLight ? vec3(1.0, 0.72, 0.48) : vec3(1.0, 0.78, 0.48));
        float diffuse = abs(dot(normal, lightDir));
        float beamMask = 1.0;
        if (entranceLight) {
            vec3 beamDirection = vec3(0.0, -1.0, 0.0);
            beamMask = smoothstep(0.82, 0.96, dot(-lightDir, beamDirection));
            diffuse = max(dot(normal, lightDir), 0.0) * beamMask;
        }
        lamps += tint * intensity * diffuse / attenuation;
        float specularScale = entranceLight ? 0.35 : (boothLight ? 0.65 : 0.2);
        specular += specularStrength * specularScale * beamMask *
            pow(max(dot(reflect(-lightDir, normal), viewDir), 0.0), shininess) / attenuation;
    }

    vec3 lit = base * (light + lamps) + vec3(specular);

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
