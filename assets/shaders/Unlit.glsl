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
uniform int u_EntityID;

out vec2 v_TexCoord;
out vec3 v_Normal;

void main() {
    v_TexCoord = a_TexCoord;
    v_Normal = a_Normal;
    gl_Position = u_ViewProjection * u_Model * vec4(a_Position, 1.0);
}

#type fragment
#version 410 core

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

void main() {
    float opacity = texture(u_Material.opacity, v_TexCoord).r;

    if (opacity < 0.1f) {
        discard;
    }

    color = texture(u_Material.albedo, v_TexCoord);
    float gamma = 2.2;
    color.rgb = pow(color.rgb, vec3(1.0/gamma));

    id = u_EntityID;
}
