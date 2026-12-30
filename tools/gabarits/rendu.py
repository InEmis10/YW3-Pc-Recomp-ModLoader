"""Petit moteur de rendu : dessine le personnage pour ses icônes et pour contrôler ses mouvements."""
import numpy as np
from PIL import Image


def matrix(q):
    """Quaternion x y z w -> matrice à appliquer à un vecteur colonne."""
    x, y, z, w = np.moveaxis(np.asarray(q, float), -1, 0)
    return np.moveaxis(np.array(((1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)),
                                 (2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)),
                                 (2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)))), (0, 1), (-2, -1))


def look(eye, target):
    f = np.subtract(target, eye).astype(float)
    f /= np.linalg.norm(f)
    r = np.cross(f, (0, 1, 0))
    r /= np.linalg.norm(r)
    return np.array((r, np.cross(r, f), -f)), np.array(eye, float)


def render(points, normals, uv, faces, texture, size, eye, target, fov, dark=None, smooth=3, line=(34, 32, 44)):
    """Image RGBA. dark : sommets de la coque du contour. Seules les faces vues de devant sont dessinées."""
    n = size * smooth
    basis, eye = look(eye, target)
    p = (np.asarray(points, float) - eye) @ basis.T
    f = n / 2 / np.tan(fov / 2)
    depth = -p[:, 2]
    x, y = n / 2 + f * p[:, 0] / depth, n / 2 - f * p[:, 1] / depth
    light = np.array((0.35, 0.6, 0.72)) / np.linalg.norm((0.35, 0.6, 0.72))
    shade = np.asarray(normals, float) @ basis.T @ light
    tex = np.asarray(texture.convert("RGB"), float)
    th, tw = tex.shape[:2]
    out, zbuf = np.zeros((n, n, 4), np.uint8), np.full((n, n), 1e9)
    for a, b, c in faces:
        area = (x[b] - x[a]) * (y[c] - y[a]) - (x[c] - x[a]) * (y[b] - y[a])
        if area >= -1e-9:  # y vers le bas : une face vue de devant tourne dans l'autre sens
            continue
        x0, x1 = max(0, int(min(x[a], x[b], x[c]))), min(n - 1, int(max(x[a], x[b], x[c])) + 1)
        y0, y1 = max(0, int(min(y[a], y[b], y[c]))), min(n - 1, int(max(y[a], y[b], y[c])) + 1)
        if x0 > x1 or y0 > y1:
            continue
        gx, gy = np.meshgrid(np.arange(x0, x1 + 1) + 0.5, np.arange(y0, y1 + 1) + 0.5)
        wb = ((gx - x[a]) * (y[c] - y[a]) - (x[c] - x[a]) * (gy - y[a])) / area
        wc = ((x[b] - x[a]) * (gy - y[a]) - (gx - x[a]) * (y[b] - y[a])) / area
        wa = 1 - wb - wc
        z = wa * depth[a] + wb * depth[b] + wc * depth[c]
        ok = (wa >= 0) & (wb >= 0) & (wc >= 0) & (z < zbuf[y0:y1 + 1, x0:x1 + 1])
        if not ok.any():
            continue
        wa, wb, wc = wa[ok], wb[ok], wc[ok]
        if dark is not None and dark[a]:
            color = np.array(line, float)[None].repeat(len(wa), 0)
        else:
            u, v = (wa * uv[a][k] + wb * uv[b][k] + wc * uv[c][k] for k in (0, 1))
            color = tex[np.clip((v * th).astype(int), 0, th - 1), np.clip((u * tw).astype(int), 0, tw - 1)]
            s = wa * shade[a] + wb * shade[b] + wc * shade[c]
            color = color * (0.72 + 0.28 * np.clip((s - 0.12) / 0.16, 0, 1))[:, None]
        zbuf[y0:y1 + 1, x0:x1 + 1][ok] = z[ok]
        out[y0:y1 + 1, x0:x1 + 1][ok] = np.concatenate((np.clip(color, 0, 255), np.full((len(color), 1), 255.0)), 1).astype(np.uint8)
    im = Image.fromarray(out, "RGBA")
    # réduction sans bord sombre : couleurs multipliées par la transparence
    a = np.asarray(im, float)
    a[:, :, :3] *= a[:, :, 3:] / 255
    a = a.reshape(size, smooth, size, smooth, 4).mean((1, 3))
    a[:, :, :3] /= np.maximum(a[:, :, 3:], 1) / 255
    return Image.fromarray(np.clip(a, 0, 255).astype(np.uint8), "RGBA")
