#type vertex
#version 410 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec2 a_TexCoord;
layout(location = 2) in vec3 a_Normal;
//layout(location = 3) in vec4 a_Color;

layout(std140) uniform Camera {
    mat4 u_ViewProjection;
};

uniform mat4 u_Model;
uniform int u_EntityID;

//out vec4 v_Color;
out vec2 v_TexCoord;
out vec3 v_Normal;

void main() {
    //v_Color = a_Color;
    v_TexCoord = a_TexCoord;
    v_Normal = a_Normal;
    gl_Position = u_ViewProjection * u_Model * vec4(a_Position, 1.0);
}

#type fragment
#version 410 core

struct Material {
    sampler2D albedo;
};

layout(location = 0) out vec4 color;
layout(location = 1) out int id;

uniform Material u_Material;
uniform int u_EntityID;

//in vec4 v_Color;
in vec2 v_TexCoord;
in vec3 v_Normal;

void main() {
    //color = v_Color;
    //color = vec4(abs(v_Normal), 1.0);
    color = texture(u_Material.albedo, v_TexCoord);
    id = u_EntityID;
}
