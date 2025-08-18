#version 450 core
in vec3 vN;
in vec2 vUV;

uniform sampler2D uAtlas;
out vec4 FragColor;

void main(){
  vec3 L = normalize(vec3(0.4, 0.7, 0.2));
  float ndl = clamp(dot(normalize(vN), L), 0.0, 1.0);
  vec3 base = texture(uAtlas, vUV).rgb;
  vec3 shaded = base*(0.2 + 0.8*ndl);
  FragColor = vec4(shaded, 1.0);
}