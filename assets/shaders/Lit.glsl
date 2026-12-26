#type vertex
#version 410 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec2 a_TexCoord;
layout(location = 2) in vec3 a_Normal;

layout(std140) uniform Camera {
    mat4 u_ViewProjection;
    vec3 u_CameraPos;
};

uniform mat4 u_Model;
//uniform mat3 u_ModelNormal;
uniform int u_EntityID;
uniform mat4 u_LightSpaceMatrix;

out vec2 v_TexCoord;
out vec3 v_Normal;
out vec3 v_WorldPosition;
out vec4 v_FragPosLightSpace;

void main() {
    v_TexCoord = a_TexCoord;
    //v_Normal = u_ModelNormal * a_Normal; // TODO: compute ModelNormal on the CPU
    v_Normal = transpose(inverse(mat3(u_Model))) * a_Normal;
    v_WorldPosition = vec3(u_Model * vec4(a_Position, 1.0));
    v_FragPosLightSpace = u_LightSpaceMatrix * vec4(v_WorldPosition, 1.0);
    gl_Position = u_ViewProjection * vec4(v_WorldPosition, 1.0);
}

#type fragment
#version 410 core
layout(std140) uniform Camera {
    mat4 u_ViewProjection;
    vec3 u_CameraPos;
};

layout(std140) uniform DirectionalLight {
    vec3 dirDirection;
    vec3 dirColor;
    vec3 dirIntensity;
};

struct Material {
    sampler2D albedo;
    sampler2D opacity;
    sampler2D emissive;
    sampler2D specular;

    float shininess;
};

layout(location = 0) out vec4 fragColor;
layout(location = 1) out int id;

uniform Material u_Material;
uniform sampler2D u_ShadowMap;
uniform int u_EntityID;

in vec2 v_TexCoord;
in vec3 v_Normal;
in vec3 v_WorldPosition;
in vec4 v_FragPosLightSpace;

float ShadowCalculation(vec4 fragPosLightSpace, float bias) {
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w; // perspective divide
    projCoords = projCoords * 0.5 + 0.5;
    float closestDepth = texture(u_ShadowMap, projCoords.xy).r;
    float currentDepth = projCoords.z;
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(u_ShadowMap, 0);
    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
            float pcfDepth = texture(u_ShadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }
    shadow /= 9.0;

    if (projCoords.z > 1.0 || projCoords.z < 0.0) {
        shadow = 0.0;
    }

    return shadow;
}

void main() {
    float opacity = texture(u_Material.opacity, v_TexCoord).r;

    if (opacity < 0.1f) {
        discard;
    }

    vec3 color = texture(u_Material.albedo, v_TexCoord).rgb;
    vec3 normal = normalize(v_Normal);

    vec3 ambient = dirIntensity.x * dirColor;
    vec3 lightDir = normalize(-dirDirection);
    float diff = max(dot(lightDir, v_Normal), 0.0);
    vec3 diffuse = diff * dirIntensity.y * dirColor;

    vec3 viewDir = normalize(u_CameraPos - v_WorldPosition);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), u_Material.shininess);
    vec3 specular = dirIntensity.z * spec * dirColor * vec3(texture(u_Material.specular, v_TexCoord));

    float shadow = ShadowCalculation(v_FragPosLightSpace, 0.00005);

    vec3 emission = texture(u_Material.emissive, v_TexCoord).rgb;
    vec3 lighting = (ambient + (1.0 - shadow) * (diffuse + specular)) * color + emission;

    fragColor = vec4(lighting, opacity);
    //fragColor = vec4(1 - shadow, 1 - shadow, 1 - shadow, opacity);

    float gamma = 2.2;
    fragColor.rgb = pow(fragColor.rgb, vec3(1.0 / gamma));

    id = u_EntityID;
}
