#version 330 core
in vec3 vertexNormal;
in vec3 vertexFragmentPos;
in vec2 vertexTextureCoordinate;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPosition;
uniform sampler2D uTexture;
uniform vec2 uvScale;
out vec4 fragmentColor;
void main() {
    vec3 norm=normalize(vertexNormal);
    vec3 lightDirection=normalize(lightPos-vertexFragmentPos);
    vec3 ambient=0.3*lightColor;
    vec3 diffuse=max(dot(norm,lightDirection),0.0)*lightColor;
    vec3 viewDirection=normalize(viewPosition-vertexFragmentPos);
    vec3 reflection=reflect(-lightDirection,norm);
    vec3 specular=0.8*pow(max(dot(viewDirection,reflection),0.0),16.0)*lightColor;
    vec3 material=texture(uTexture,vertexTextureCoordinate*uvScale).rgb;
    fragmentColor=vec4((ambient+diffuse+specular)*material,1.0);
}
