#type vertex
#version 410 core

layout(location = 0) in vec3 a_Position;
//layout(location = 1) in vec4 a_Color;
//layout(location = 2) in vec2 a_TexCoord;

layout(std140) uniform Camera {
    mat4 u_ViewProjection;
};

uniform mat4 u_Model;
uniform int u_EntityID;

//out vec4 v_Color;
//out vec2 v_TexCoord;

void main() {
    //v_Color = a_Color;
    //v_TexCoord = a_TexCoord;

    gl_Position = u_ViewProjection * u_Model * vec4(a_Position, 1.0);
}

#type fragment
#version 410 core

//struct Material {
//    sampler2D texture_diffuse;
//};

layout(location = 0) out vec4 color;
layout(location = 1) out int id;

//uniform Material u_Material;
uniform int u_EntityID;

//in vec4 v_Color;
//in vec2 v_TexCoord;

void main() {
    //color = v_Color;
    //color = texture(u_Material.texture_diffuse, v_TexCoord);
    color = vec4(0.8, 0.2, 0.3, 1.0);
    id = u_EntityID;
}
