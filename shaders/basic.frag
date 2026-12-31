#version 330 core
in vec3 worldPos;
in vec3 localPos;
out vec4 result;

// ---------- object ----------
uniform vec3 color;
uniform float alpha;
uniform sampler2D tex;
uniform int useTex, useLocalTex, glow;
uniform int detail;        // 1 planks, 2 steel, 3 ribs, 4 cloth, 5 pineapple, 6 grass, 7 inner wall
uniform int smoothShell;
uniform float specularStrength, shininess;
uniform float roughness, metallic, pbrStrength;

// ---------- scene ----------
uniform vec3 cameraPos;
uniform float time, night, surfaceY;
uniform int underwater;

// ---------- outdoor lights ----------
uniform vec3 lightPos[3];
uniform vec3 parkLightPos[12];
uniform vec3 shipPos[8];
uniform vec3 shipColor[8];
uniform vec3 spotPos, spotDir;
uniform int headOn;
uniform vec3 headPos[2];
uniform vec3 headDir;

// ---------- pineapple house ----------
uniform int houseScene, shellCut;
uniform float shellScale;
uniform float windowAngle[5];
uniform float windowY, windowRadius, doorHalfWidth, doorTop;
uniform vec3 houseCenter;
uniform vec3 houseLightPos[4];
uniform vec3 houseProjectorPos[6];
uniform vec3 houseLanternPos[10];

// ---------- cutting and mirrors ----------
uniform float clipY;
uniform vec4 clipPlane;
uniform int cutSub, eyeCutout, mirror;
uniform mat4 toSub;
uniform sampler2D reflection;
uniform vec2 screenSize;

const float PI = 3.14159265359;
const vec3 sunDir = normalize(vec3(0.4, 1.0, 0.3));
const vec3 lightColor[3] = vec3[3](vec3(1.0, 0.9, 0.6), vec3(1.0, 0.9, 0.6), vec3(1.0, 0.8, 0.4));

// ===================== noise =====================
float hash(vec3 p) {
    p = fract(p * 0.1031);
    p += dot(p, p.yzx + 33.33);
    return fract((p.x + p.y) * p.z);
}

float valueNoise(vec3 p) {
    vec3 i = floor(p);
    vec3 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    float a = mix(hash(i),                 hash(i + vec3(1, 0, 0)), f.x);
    float b = mix(hash(i + vec3(0, 1, 0)), hash(i + vec3(1, 1, 0)), f.x);
    float c = mix(hash(i + vec3(0, 0, 1)), hash(i + vec3(1, 0, 1)), f.x);
    float d = mix(hash(i + vec3(0, 1, 1)), hash(i + vec3(1, 1, 1)), f.x);
    return mix(mix(a, b, f.y), mix(c, d, f.y), f.z);
}

float fbm(vec3 p) {
    float value = 0.0, amp = 0.5;
    for (int i = 0; i < 4; i++) {
        value += amp * valueNoise(p);
        p *= 2.03;
        amp *= 0.5;
    }
    return value;
}

// ===================== shapes to cut =====================
bool insideSubmarine() {
    return length(vec3(toSub * vec4(worldPos, 1.0)) / vec3(2.5, 1.2, 1.2)) < 1.0;
}

bool insideEyeHole() {
    if (localPos.x <= 2.0) return false;
    vec2 eye = vec2(localPos.y - 0.28, abs(localPos.z) - 0.43) / vec2(0.36, 0.27);
    return dot(eye, eye) < 1.0;
}

bool insidePineapple(vec3 world) {
    vec3 p = world - houseCenter;
    vec3 e = vec3(p.x / 7.92, (p.y - 4.2) / 6.93, p.z / 7.92);
    return dot(e, e) < 1.0 && p.y > -0.1 && p.y < 6.2;
}

bool isOpening() {   // door and windows of the house
    vec3 p = worldPos - houseCenter;
    p = vec3(-p.z, p.y, p.x);
    p.xz /= shellScale;
    float t = (p.y - 4.2) / 7.0;
    float r = 8.0 * sqrt(max(1.0 - t * t, 0.0));
    float angle = atan(p.x, -p.z);
    if (p.z < 0.0 && abs(r * sin(angle)) < doorHalfWidth && p.y < doorTop) return true;
    for (int i = 0; i < 5; i++) {
        float d = angle - windowAngle[i];
        d -= 2.0 * PI * floor(d / (2.0 * PI) + 0.5);
        if (length(vec2(d * r, p.y - windowY)) < windowRadius) return true;
    }
    return false;
}

bool isHidden() {
    if (worldPos.y < clipY) return true;
    if (shellCut == 1 && isOpening()) return true;
    if (dot(clipPlane.xyz, worldPos) + clipPlane.w < 0.0) return true;
    if (cutSub == 1 && insideSubmarine()) return true;
    if (eyeCutout == 1 && insideEyeHole()) return true;
    return false;
}

// ===================== surface =====================
vec3 getNormal(vec3 viewDir) {
    vec3 n = normalize(cross(dFdx(worldPos), dFdy(worldPos)));
   if (smoothShell == 1)   // turned 90 degrees with the house
    n = normalize(vec3((localPos.z) / 64.0, (localPos.y - 4.2) / 49.0, -localPos.x / 64.0));
    return dot(n, viewDir) < 0.0 ? -n : n;
}

vec3 baseColor(vec3 normal) {
    if (useTex == 0) return color;
    vec3 p = useLocalTex == 1 ? localPos : worldPos;
    vec2 uv;
    if (abs(normal.y) > 0.7)                uv = p.xz;
    else if (abs(normal.x) > abs(normal.z)) uv = p.zy;
    else                                    uv = p.xy;
    return color * texture(tex, uv * 0.25).rgb;
}

vec3 pineappleSkin(vec3 base) {
    vec3 q = localPos;
    float u = atan(q.z, q.x) * 25.0 / (2.0 * PI);
    float v = q.y * 1.12;
    vec2 cell = vec2(fract(u + v), fract(u - v));
    float radius = length((cell - 0.5) * vec2(1.0, 0.88));
    float edge = min(min(cell.x, 1.0 - cell.x), min(cell.y, 1.0 - cell.y));
    float groove = 1.0 - smoothstep(0.018, 0.095, edge);
    float eye = 1.0 - smoothstep(0.25, 0.49, radius);

    base *= 0.88 + fbm(q * 1.35) * 0.22;
    base *= 0.975 + valueNoise(q * 15.0) * 0.045 + valueNoise(q * 48.0) * 0.018;
    base = mix(base, mix(vec3(0.68, 0.31, 0.035), vec3(0.94, 0.59, 0.12), eye * 0.65), eye * 0.34);
    return mix(base, vec3(0.30, 0.125, 0.018), groove * 0.68);
}

vec3 innerWall(vec3 base) {
    vec3 q = localPos;
    float u = atan(q.z, q.x) * 7.6;
    if (q.y < 1.15) {   // wood panels
        float seam = step(0.93, fract(u * 1.6));
        return vec3(0.50, 0.29, 0.14) * (1.0 - 0.3 * seam) * (0.9 + 0.2 * valueNoise(q * vec3(9.0, 1.5, 9.0)));
    }
    if (q.y < 1.30) return vec3(0.86, 0.66, 0.30);   // rail
    return base * (0.96 + 0.06 * step(0.5, fract(u * 0.8)));
}

vec3 addDetail(vec3 base) {
    vec3 q = localPos;
    if (detail == 1) {
        float seam = step(0.9, fract((q.y + q.z * 0.999) * 2.2));
        float grain = sin(q.x * 3.0 + floor((q.y + q.z) * 2.2) * 5.0);
        base *= (1.0 - 0.35 * seam) * (0.92 + 0.08 * grain);
    }
    if (detail == 2) {
        float seam = max(step(0.97, fract(q.x * 0.35)), step(0.96, fract(q.y * 0.9)));
        float rust = smoothstep(0.65, 1.0, sin(q.x * 2.3) * sin(q.x * 0.71 + 2.0)) * smoothstep(1.5, -1.0, q.y);
        base = mix(base * (1.0 - 0.25 * seam), vec3(0.35, 0.16, 0.06), rust * 0.7);
    }
    if (detail == 3) base *= 0.82 + 0.18 * step(0.5, fract((q.x + q.z) * 2.5));
    if (detail == 4) base *= 1.0 - 0.18 * step(0.92, fract(q.z * 1.1));
    if (detail == 5) base = pineappleSkin(base);
    if (detail == 7) base = innerWall(base);

    if (pbrStrength > 0.0) {   // tiny color variation
        float a = sin(worldPos.x * 17.0 + sin(worldPos.z * 8.0)) * sin(worldPos.y * 13.0 + worldPos.z * 11.0);
        float b = sin(worldPos.x * 4.3 + worldPos.y * 5.7) * cos(worldPos.z * 6.1 - worldPos.y * 3.2);
        base *= 0.955 + 0.025 * a + 0.018 * b + 0.035 * fbm(worldPos * 0.72) + 0.012 * valueNoise(worldPos * 22.0);
    }
    return base;
}

// ===================== lights =====================
float shine(vec3 dir, vec3 normal, vec3 viewDir) {
    return pow(max(dot(reflect(-dir, normal), viewDir), 0.0), shininess);
}

float wrap(vec3 normal, vec3 dir) {   // soft indoor shading
    return clamp((dot(normal, dir) + 0.35) / 1.35, 0.0, 1.0);
}

vec3 postLamps(vec3 normal, vec3 viewDir, inout float specular) {
    vec3 sum = vec3(0.0);
    for (int i = 0; i < 3; i++) {
        vec3 toLight = lightPos[i] - worldPos;
        float d = length(toLight);
        vec3 dir = toLight / d;
        float fade = 1.0 + 0.02 * d * d;
        sum += lightColor[i] * abs(dot(normal, dir)) / fade;
        specular += specularStrength * shine(dir, normal, viewDir) / fade;
    }
    return sum;
}

vec3 parkLamps(vec3 normal, vec3 viewDir, inout float specular) {
    vec3 sum = vec3(0.0);
    for (int i = 0; i < 12; i++) {
        vec3 toLight = parkLightPos[i] - worldPos;
        float d = length(toLight);
        vec3 dir = toLight / d;

        float falloff = 0.10, power = 1.8, gloss = 0.2, mask = 1.0;
        vec3 tint = vec3(1.0, 0.78, 0.48);
        float diffuse = abs(dot(normal, dir));

        if (i >= 10) {          // booth
            power = 0.12; gloss = 0.65;
            tint = vec3(1.0, 0.72, 0.48);
        } else if (i >= 8) {    // entrance, pointing down
            falloff = 0.015; power = 2.5; gloss = 0.35;
            tint = vec3(1.0, 0.86, 0.66);
            mask = smoothstep(0.82, 0.96, dir.y);
            diffuse = max(dot(normal, dir), 0.0) * mask;
        }

        float fade = 1.0 + falloff * d * d;
        sum += tint * power * diffuse / fade;
        specular += specularStrength * gloss * mask * shine(dir, normal, viewDir) / fade;
    }
    return sum;
}

vec3 shipLamps(vec3 normal) {
    vec3 sum = vec3(0.0);
    for (int i = 0; i < 8; i++) {
        vec3 toLight = shipPos[i] - worldPos;
        float d = length(toLight);
        sum += shipColor[i] * (0.3 + 1.5 * night) * (0.3 + 0.7 * abs(dot(normal, toLight / d))) / (1.0 + 0.04 * d * d);
    }
    return sum;
}

vec3 searchLight() {
    vec3 v = worldPos - spotPos;
    float cone = smoothstep(0.96, 0.99, dot(normalize(v), spotDir));
    return vec3(1.0, 0.97, 0.85) * cone * night * 3.0 / (1.0 + 0.001 * dot(v, v));
}

vec3 headLights(vec3 normal, out float inBeam) {
    vec3 sum = vec3(0.0);
    inBeam = 0.0;
    if (headOn == 0) return sum;
    for (int i = 0; i < 2; i++) {
        vec3 toLight = headPos[i] - worldPos;
        float d = length(toLight);
        vec3 dir = toLight / d;
        float power = smoothstep(0.75, 0.95, dot(-dir, headDir)) / (1.0 + 0.001 * d * d);
        sum += vec3(1.0, 0.95, 0.7) * power * (0.6 + 0.4 * max(dot(normal, dir), 0.0)) * 2.5;
        inBeam = max(inBeam, power);
    }
    return sum;
}

// ===================== pineapple house lighting =====================
vec3 cinematic(vec3 c) {
    c = max(c, vec3(0.0));
    c = clamp((c * (2.51 * c + 0.03)) / (c * (2.43 * c + 0.59) + 0.14), 0.0, 1.0);
    float luma = dot(c, vec3(0.2126, 0.7152, 0.0722));
    c = mix(vec3(luma), c, 1.10);
    c *= mix(vec3(0.94, 1.01, 1.08), vec3(1.07, 1.01, 0.92), smoothstep(0.15, 0.75, luma));
    return clamp(c, 0.0, 1.0);
}

vec3 indoorLight(vec3 normal, vec3 viewDir, inout float gloss) {
    vec3 light = vec3(0.055, 0.048, 0.043);
    for (int i = 0; i < 4; i++) {
        vec3 toLight = houseLightPos[i] - worldPos;
        float d = max(length(toLight), 0.01);
        vec3 dir = toLight / d;
        vec3 tint = i == 0 ? vec3(1.0, 0.86, 0.66) : vec3(1.0, 0.62, 0.30);
        float power = i == 0 ? 1.55 / (1.0 + 0.055 * d * d) : 1.15 / (1.0 + 0.24 * d * d);
        light += tint * power * wrap(normal, dir);
        gloss += specularStrength * power * shine(dir, normal, viewDir);
    }
    return light;
}

vec3 gardenLight(vec3 normal, vec3 viewDir, inout float gloss) {
    vec3 light = mix(vec3(0.20, 0.25, 0.33), vec3(0.06, 0.08, 0.16), night);
    for (int i = 0; i < 6; i++) {
        vec3 toLight = houseProjectorPos[i] - worldPos;
        float d = max(length(toLight), 0.01);
        vec3 dir = toLight / d;
        vec3 aim = normalize(houseCenter + vec3(0.0, 3.5, 0.0) - houseProjectorPos[i]);
        float power = 0.78 * smoothstep(0.55, 0.92, dot(-dir, aim)) / (1.0 + 0.006 * d * d);
        light += vec3(1.0, 0.84, 0.60) * power * wrap(normal, dir);
        gloss += specularStrength * 0.4 * power * shine(dir, normal, viewDir);
    }
    for (int i = 0; i < 10; i++) {
        vec3 toLight = houseLanternPos[i] - worldPos;
        float d = max(length(toLight), 0.01);
        float power = (i < 4 ? 0.75 : 0.40) / (1.0 + (i < 4 ? 0.35 : 1.1) * d * d);
        light += vec3(1.0, 0.62, 0.26) * power * clamp(dot(normal, toLight / d) * 0.6 + 0.4, 0.0, 1.0);
    }
    return light;
}

vec3 shadePineapple(vec3 base, vec3 normal, vec3 viewDir) {
    bool indoors = insidePineapple(worldPos);
    float gloss = 0.0;
    vec3 light = indoors ? indoorLight(normal, viewDir, gloss) : gardenLight(normal, viewDir, gloss);

    float ao = 1.0;   // darker corners
    float h = worldPos.y - houseCenter.y;
    if (indoors && abs(normal.y) < 0.5)
        ao = 0.58 + 0.42 * smoothstep(0.0, 0.9, h) * (1.0 - 0.78 * smoothstep(4.7, 6.1, h));

    vec3 c = cinematic((base * light * ao + vec3(gloss)) * 0.82);
    if (!indoors) {
        float haze = 1.0 - exp(-distance(worldPos, cameraPos) * 0.0035);
        c = mix(c, vec3(0.07, 0.30, 0.44) * (1.0 - 0.8 * night), haze);
    }
    if (insidePineapple(cameraPos)) {   // vignette
        vec2 v = gl_FragCoord.xy / screenSize - 0.5;
        c *= 1.0 - 0.38 * smoothstep(0.12, 0.55, dot(v, v) * 1.4);
    }
    return c;
}

// ===================== PBR (GGX) =====================
float geometry(float nDotX, float r) {
    float k = (r + 1.0) * (r + 1.0) / 8.0;
    return nDotX / max(nDotX * (1.0 - k) + k, 0.0001);
}

vec3 pbrSun(vec3 base, vec3 N, vec3 V) {
    vec3 H = normalize(V + sunDir);
    float nl = max(dot(N, sunDir), 0.0);
    float nv = max(dot(N, V), 0.001);
    float nh = max(dot(N, H), 0.0);
    float r = clamp(roughness, 0.08, 1.0);
    float m = clamp(metallic, 0.0, 1.0);

    float a2 = r * r * r * r;
    float den = nh * nh * (a2 - 1.0) + 1.0;
    float D = a2 / max(PI * den * den, 0.0001);
    float G = geometry(nv, r) * geometry(nl, r);
    vec3 F0 = mix(vec3(0.04), base, m);
    vec3 F = F0 + (1.0 - F0) * pow(clamp(1.0 - max(dot(H, V), 0.0), 0.0, 1.0), 5.0);

    vec3 spec = D * G * F / max(4.0 * nv * nl, 0.001);
    vec3 diffuse = (1.0 - F) * (1.0 - m) * base / PI;
    return (diffuse + spec) * vec3(1.0, 0.94, 0.82) * nl;
}

vec3 applyPbr(vec3 lit, vec3 base, vec3 N, vec3 V, vec3 lamps, float specular) {
    vec3 ambient = base * mix(vec3(0.24, 0.27, 0.30), vec3(0.045, 0.065, 0.11), night);
    float rim = pow(1.0 - max(dot(N, V), 0.0), 5.0);
    vec3 rimTint = mix(vec3(0.10, 0.30, 0.38), vec3(0.20, 0.24, 0.34), night);
    vec3 pbr = ambient + pbrSun(base, N, V) * (1.0 - night) + base * lamps
             + vec3(specular) * 0.18 + rimTint * rim * 0.10;
    return mix(lit, pbr, clamp(pbrStrength, 0.0, 1.0));
}

// ===================== water =====================
float caustics() {
    vec2 a = worldPos.xz * 0.34;
    vec2 b = worldPos.xz * 0.21;
    float w1 = sin(a.x + time * 0.72) * sin(a.y - time * 0.61);
    float w2 = sin((a.x + a.y) * 0.72 - time * 0.48) * sin((a.x - a.y) * 0.83 + time * 0.57);
    float w3 = sin(b.x - time * 0.31) * sin(b.y + time * 0.37);
    float veins = 1.0 - smoothstep(0.05, 0.42, abs(w1 + w2 + w3 * 0.45));
    return veins * veins;
}

vec3 waterPatterns(vec3 base, vec3 normal) {
    vec3 sum = vec3(0.0);
    if (worldPos.y >= surfaceY || insideSubmarine()) return sum;

    if (underwater == 1 && normal.y > 0.58 && night < 0.8) {
        float fade = 1.0 - smoothstep(18.0, 75.0, surfaceY - worldPos.y);
        sum += vec3(0.10, 0.34, 0.40) * caustics() * fade * (1.0 - night) * 0.24;
    }
    if (abs(normal.y) > 0.5) {
        float w = sin(worldPos.x * 1.3 + time) + sin(worldPos.z * 1.7 - time * 1.3);
        sum += base * pow(clamp(w / 4.0 + 0.5, 0.0, 1.0), 4.0) * 0.25 * (1.0 - night);
    }
    return sum;
}

vec3 addWater(vec3 lit, float inBeam) {
    float dist = distance(worldPos, cameraPos);
    float depth = max(surfaceY - worldPos.y, 0.0);
    vec3 fogColor = underwater == 1 ? vec3(0.10, 0.45, 0.65) : vec3(0.25, 0.45, 0.60);
    fogColor *= 1.0 - 0.75 * night;
    float density = 0.003;

    if (underwater == 1) {
        float path = dist * (0.55 + min(depth * 0.012, 0.65));
        lit *= exp(-path * vec3(0.010, 0.0045, 0.0018));   // red fades first
        fogColor = mix(fogColor, vec3(0.035, 0.19, 0.29), smoothstep(12.0, 95.0, depth) * 0.42);
        density = 0.0085 * (1.0 + min(depth * 0.0025, 0.16));
    } else {
        lit *= 0.7;
        lit = mix(lit, vec3(0.05, 0.25, 0.45), clamp((surfaceY - worldPos.y) * 0.08, 0.0, 0.85));
    }

    float fog = clamp(1.0 - exp(-dist * density), 0.0, 0.94);
    fog *= 1.0 - 0.8 * inBeam;
    return mix(lit, fogColor, fog);
}

void addReflection(vec3 viewDir) {
    vec2 uv = gl_FragCoord.xy / screenSize;
    if (mirror == 2) {   // porthole
        result = vec4(mix(result.rgb, texture(reflection, uv).rgb, 0.92), 0.95);
    }
    if (mirror == 1) {   // water surface
        vec2 ripple = vec2(sin(worldPos.x * 0.9 + time * 1.4) + sin(worldPos.z * 2.3 - time * 2.0),
                           cos(worldPos.z * 1.1 + time * 1.1) + sin(worldPos.x * 2.7 + time * 1.7)) * 0.004;
        vec3 seen = texture(reflection, uv + ripple).rgb;
        float amount = mix(0.2, 0.9, pow(1.0 - abs(viewDir.y), 3.0));
        result = vec4(mix(result.rgb, seen, amount), mix(alpha, 0.95, amount));
    }
}

// ===================== main =====================
void main() {
    // 1. hidden or glowing pixels
    if (isHidden()) discard;
    if (glow == 1) { result = vec4(color, alpha); return; }

    // 2. surface
    vec3 viewDir = normalize(cameraPos - worldPos);
    vec3 normal = getNormal(viewDir);
    vec3 base = baseColor(normal);
    if (detail == 6) normal = vec3(0.0, 1.0, 0.0);   // grass
    base = addDetail(base);

    // 3. the house has its own lighting
    if (houseScene == 1) {
        result = vec4(shadePineapple(base, normal, viewDir), alpha);
        return;
    }

    // 4. outdoor lighting
    float sunAmount = abs(dot(normal, sunDir));
    vec3 sun = mix(vec3(0.55 + 0.45 * sunAmount), vec3(0.22, 0.30, 0.48) * (1.0 + sunAmount), night);
    float specular = specularStrength * (1.0 - night) * shine(sunDir, normal, viewDir);
    if (detail == 5) specular *= 1.08;

    float inBeam;
    vec3 lamps = postLamps(normal, viewDir, specular)
               + parkLamps(normal, viewDir, specular)
               + shipLamps(normal)
               + searchLight()
               + headLights(normal, inBeam);

    vec3 lit = base * (sun + lamps) + vec3(specular);
    if (pbrStrength > 0.0) lit = applyPbr(lit, base, normal, viewDir, lamps, specular);

    if (detail > 0 && detail < 4) {   // shine on ships
        vec3 halfway = normalize(sunDir + viewDir);
        lit += vec3(0.25) * pow(abs(dot(normal, halfway)), 40.0) * (1.0 - night);
    }

    // 5. water and reflections
    lit += waterPatterns(base, normal);
    result = vec4(addWater(lit, inBeam), alpha);
    addReflection(viewDir);
}