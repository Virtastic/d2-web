// The full-colour scene as a finished picture. In eight bits a channel a slow fall of light shows as
// bands: half a step of noise, the same at a pixel in every frame, hides them. Black stays black. For a
// bright display with enhance.mjs drawing after it, the colours go on as they are (raw).
export const RESOLVE_WGSL = /* wgsl */ `
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}
@group(0) @binding(0) var scene: texture_2d<f32>;
override wide: bool = false;
override raw: bool = false;
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let c = textureLoad(scene, vec2i(p.xy), 0).rgb;
  if (raw) { return vec4f(c, 1.0); }
  // A bright display shows what adds up to more than white, up to 1.6 of it.
  if (wide) { return vec4f(select(c, 1.6 - 0.6 * exp((1.0 - c) / 0.6), c > vec3f(1.0)), 1.0); }
  let noise = fract(52.9829189 * fract(dot(floor(p.xy), vec2f(0.06711056, 0.00583715)))) - 0.5;
  return vec4f(clamp(c + select(vec3f(0.0), vec3f(noise / 255.0), c > vec3f(0.5 / 255.0)), vec3f(0.0), vec3f(1.0)), 1.0);
}`;
