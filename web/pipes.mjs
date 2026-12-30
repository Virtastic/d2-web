// The render pipelines, each made once. One that a frame needs now is made on the spot, and the
// graphics card then compiles it while the frame waits: 80 to 180 ms for the first frames of a game.
// So those a choice of enhancements needs are asked for ahead (ready), which holds nothing up.
export function createPipeCache(device) {
  const made = new Map();
  const asked = new Set();
  return {
    // describe: gives a render pipeline's descriptor.
    get(name, describe) {
      if (!made.has(name)) made.set(name, device.createRenderPipeline(describe()));
      return made.get(name);
    },
    // Settles when it is there, whether or not it could be made: get() says what is wrong with it.
    async ready(name, describe) {
      if (made.has(name) || asked.has(name)) return;
      asked.add(name);
      try {
        const pipeline = await device.createRenderPipelineAsync(describe());
        // One made on the spot meanwhile stays: bind groups were made for it.
        if (!made.has(name)) made.set(name, pipeline);
      } catch { /* the device is gone, or get() will tell */ }
    },
  };
}
