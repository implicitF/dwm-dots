#version 330
// a very fine, still grain over glass windows: makes them look matte instead of shiny
in vec2 texcoord;
uniform sampler2D tex;
vec4 default_post_processing(vec4 c);
float rnd(vec2 p) { vec3 q = fract(vec3(p.xyx) * 0.1031); q += dot(q, q.yzx + 33.33); return fract((q.x + q.y) * q.z); }
vec4 window_shader() {
  vec4 c = texelFetch(tex, ivec2(texcoord), 0);
  float g = (rnd(floor(texcoord)) - 0.5) * 0.028;
  c.rgb = clamp(c.rgb + g * c.a, 0.0, c.a);
  return default_post_processing(c);
}
