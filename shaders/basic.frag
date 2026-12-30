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

uniform int glow;           // 1 = draw as pure light (sun, windows, lanterns)
uniform int detail;         // 0 none, 1 planks, 2 steel + rust, 3 ribs, 4 cloth
uniform float night;        // 0 = day, 1 = night
uniform vec3 shipPos[8];    // lights on the ships
uniform vec3 shipColor[8];
uniform vec3 spotPos;       // the searchlight
uniform vec3 spotDir;
uniform int headOn;         // 1 = submarine headlights are on
uniform vec3 headPos[2];
uniform vec3 headDir;
uniform float clipY;        // hide everything lower than this (used by the mirror pass)
uniform int underwater;     // is the real camera inside the ocean?
uniform int mirror;         // 1 = this is the water that reflects
uniform int cutSub;         // 1 = no water inside the submarine
uniform int eyeCutout;      // 1 = cut the two front eye openings
uniform mat4 toSub;         // turns a world position into the submarine's space
uniform sampler2D reflection;
uniform vec2 screenSize;

void main() {
    if (worldPos.y < clipY) discard;
    // skip the water pixels that are inside the submarine hull (an egg shape 5 x 2.4 x 2.4)
    bool inSub = length(vec3(toSub * vec4(worldPos, 1.0)) / vec3(2.5, 1.2, 1.2)) < 1.0;
    if (cutSub == 1 && inSub) discard;

    // Real oval openings in the submarine's front hull.
    if (eyeCutout == 1 && localPos.x > 2.0) {
        vec2 eye = vec2(localPos.y - 0.28, abs(localPos.z) - 0.43);
        vec2 radius = vec2(0.36, 0.27);
        if (dot(eye / radius, eye / radius) < 1.0)
            discard;
    }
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

    // surface details for the ships
    vec3 q = localPos;
    if (detail == 1) {                              // planks
        float seam = step(0.9, fract((q.y + q.z * 0.999) * 2.2));
        float grain = sin(q.x * 3.0 + floor((q.y + q.z) * 2.2) * 5.0);
        base *= (1.0 - 0.35 * seam) * (0.92 + 0.08 * grain);
    }
    if (detail == 2) {                              // steel plates and rust streaks
        float seam = max(step(0.97, fract(q.x * 0.35)), step(0.96, fract(q.y * 0.9)));
        float rust = smoothstep(0.65, 1.0, sin(q.x * 2.3) * sin(q.x * 0.71 + 2.0)) * smoothstep(1.5, -1.0, q.y);
        base = mix(base * (1.0 - 0.25 * seam), vec3(0.35, 0.16, 0.06), rust * 0.7);
    }
    if (detail == 3) base *= 0.82 + 0.18 * step(0.5, fract((q.x + q.z) * 2.5));   // ribs
    if (detail == 4) base *= 1.0 - 0.18 * step(0.92, fract(q.z * 1.1));           // cloth seams

    // 2. sun (or blue moon) + ambient
    vec3 sunDir = normalize(vec3(0.4, 1.0, 0.3));
    vec3 light = mix(vec3(0.55 + 0.45 * abs(dot(normal, sunDir))),
                     vec3(0.22, 0.30, 0.48) * (1.0 + abs(dot(normal, sunDir))), night);
    float specular = specularStrength * (1.0 - night) *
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

    // ship lights (much stronger at night)
    for (int i = 0; i < 8; i++) {
        vec3 toLight = shipPos[i] - worldPos;
        float d = length(toLight);
        lamps += shipColor[i] * (0.3 + 1.5 * night) * (0.3 + 0.7 * abs(dot(normal, toLight / d))) / (1.0 + 0.04 * d * d);
    }

    // searchlight: bright only inside its cone
    vec3 fromSpot = worldPos - spotPos;
    float cone = smoothstep(0.96, 0.99, dot(normalize(fromSpot), spotDir));
    lamps += vec3(1.0, 0.97, 0.85) * cone * night * 3.0 / (1.0 + 0.001 * dot(fromSpot, fromSpot));

    // submarine headlights: two wide, strong spotlights
    float inBeam = 0.0;
    if (headOn == 1) {
        for (int i = 0; i < 2; i++) {
            vec3 toLight = headPos[i] - worldPos;
            float d = length(toLight);
            vec3 lightDir = toLight / d;
            float beam = smoothstep(0.75, 0.95, dot(-lightDir, headDir));   // soft edge
            float diffuse = max(dot(normal, lightDir), 0.0);
            float power = beam / (1.0 + 0.001 * d * d);
            lamps += vec3(1.0, 0.95, 0.7) * power * (0.6 + 0.4 * diffuse) * 2.5;
            inBeam = max(inBeam, power);
        }
    }

    vec3 lit = base * (light + lamps) + vec3(specular);

    // shiny highlight on the ships (Blinn-Phong)
    if (detail > 0 && detail < 4) {
        vec3 halfway = normalize(sunDir + normalize(cameraPos - worldPos));
        lit += vec3(0.25) * pow(abs(dot(normal, halfway)), 40.0) * (1.0 - night);
    }

    // 4. soft moving light ripples on flat floors under the water
    if (abs(normal.y) > 0.5 && worldPos.y < surfaceY && !inSub) {   // no water ripples indoors
        float w = sin(worldPos.x * 1.3 + time) + sin(worldPos.z * 1.7 - time * 1.3);
        lit += base * pow(clamp(w / 4.0 + 0.5, 0.0, 1.0), 4.0) * 0.25 * (1.0 - night);
    }

    // 5. fog: water color if the CAMERA is inside the ocean, thin haze if it is above
    float dist = distance(worldPos, cameraPos);
    vec3  fogColor  = underwater == 1 ? vec3(0.10, 0.45, 0.65) : vec3(0.25, 0.45, 0.60);
    fogColor *= 1.0 - 0.75 * night;
    float fog       = 1.0 - exp(-dist * (underwater == 1 ? 0.012 : 0.003));
    fog *= 1.0 - 0.8 * inBeam;      // headlights cut through the fog

    // seen from above: dim the scene, and the deeper something is, the more sea-blue it gets
    if (underwater == 0) {
        lit *= 0.7;
        float below = clamp((surfaceY - worldPos.y) * 0.08, 0.0, 0.85);
        lit = mix(lit, vec3(0.05, 0.25, 0.45), below);
    }

    result = vec4(mix(lit, fogColor, fog), alpha);

    // Submarine portholes: show the captured outside view.
    if (mirror == 2) {
        vec2 uv = gl_FragCoord.xy / screenSize;
        vec3 seen = texture(reflection, uv).rgb;
        result = vec4(mix(result.rgb, seen, 0.92), 0.95);
    }

    // 6. mirror water
    if (mirror == 1) {
        vec2 ripple = vec2(sin(worldPos.x * 0.9 + time * 1.4) + sin(worldPos.z * 2.3 - time * 2.0),
                           cos(worldPos.z * 1.1 + time * 1.1) + sin(worldPos.x * 2.7 + time * 1.7)) * 0.004;
        vec3 seen = texture(reflection, gl_FragCoord.xy / screenSize + ripple).rgb;
        // looking straight down = see into the water, looking flat = mirror
        float facing = abs(normalize(cameraPos - worldPos).y);
        float shine = mix(0.2, 0.9, pow(1.0 - facing, 3.0));
        result = vec4(mix(result.rgb, seen, shine), mix(alpha, 0.95, shine));
    }
}