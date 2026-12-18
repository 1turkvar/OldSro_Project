// Standalone XZ model. Run with Node.js. No game, database or navmesh access.
function arrival(x, z, fps, fixed) {
    const f = Math.fround;
    const X = f(x + 60), Z = f(z + 80);
    const dx = f(0.6), dz = f(0.8), step = f(30 / fps);
    let min = Infinity;
    for (let frame = 1; frame <= fps * 5; ++frame) {
        const u = f(X - x), v = f(Z - z);
        const distance = f(Math.hypot(u, v));
        const ahead = f(f(u * dx) + f(v * dz));
        min = Math.min(distance, min);
        if (step >= (fixed ? ahead : distance)) return [frame, min];
        if (fixed) {
            x = f(X - f(dx * f(ahead - step)));
            z = f(Z - f(dz * f(ahead - step)));
        } else {
            x = f(x + f(dx * step));
            z = f(z + f(dz * step));
        }
    }
    return [null, min];
}
for (const [x, fps, oldFrame, newFrame] of [
    [500, 60, 200, 201], [500, 250, 834, 834],
    [18000, 60, 200, 200], [18000, 250, null, 834]
]) {
    const before = arrival(x, x, fps, false);
    const after = arrival(x, x, fps, true);
    if (before[0] !== oldFrame || after[0] !== newFrame) throw Error('Frame mismatch');
    console.log({x, fps, before, after});
}
