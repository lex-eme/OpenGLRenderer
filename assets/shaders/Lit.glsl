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

out vec2 v_TexCoord;
out vec3 v_Normal;
out vec3 v_WorldPosition;

void main() {
    v_TexCoord = a_TexCoord;
    //v_Normal = u_ModelNormal * a_Normal;
    v_Normal = transpose(inverse(mat3(u_Model))) * a_Normal;
    v_WorldPosition = vec3(u_Model * vec4(a_Position, 1.0));
    gl_Position = u_ViewProjection * u_Model * vec4(a_Position, 1.0);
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

layout(location = 0) out vec4 color;
layout(location = 1) out int id;

uniform Material u_Material;
uniform int u_EntityID;

in vec2 v_TexCoord;
in vec3 v_Normal;
in vec3 v_WorldPosition;

void main() {
    float opacity = texture(u_Material.opacity, v_TexCoord).r;

    if (opacity < 0.1f) {
        discard;
    }

    vec3 norm = normalize(v_Normal);
    vec3 viewDir = normalize(u_CameraPos - v_WorldPosition);

    vec3 lightDir = normalize(-dirDirection);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), u_Material.shininess);

    float diff = max(dot(v_Normal, lightDir), 0.0);
    vec3 ambient = dirIntensity.x * dirColor * vec3(texture(u_Material.albedo, v_TexCoord));
    vec3 diffuse = diff * dirIntensity.y * dirColor * vec3(texture(u_Material.albedo, v_TexCoord));
    vec3 specular = dirIntensity.z * spec * vec3(texture(u_Material.specular, v_TexCoord));
    vec3 emission = texture(u_Material.emissive, v_TexCoord).rgb;

    color = vec4(ambient + diffuse + specular + emission, opacity);
    float gamma = 2.2;
    color.rgb = pow(color.rgb, vec3(1.0/gamma));

    id = u_EntityID;
}
