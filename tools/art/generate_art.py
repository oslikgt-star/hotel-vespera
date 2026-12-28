#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Gera a identidade visual e as ilustracoes conceituais ORIGINAIS do HOTEL VESPERA
usando apenas Pillow (sem imagens de terceiros). Nenhuma imagem gerada aqui e
captura de tela do jogo: todas sao arte conceitual / ilustracao grafica.

Uso:
    python3 tools/art/generate_art.py [pasta_de_saida]
Padrao de saida: docs/images
"""
import math
import os
import random
import sys

from PIL import Image, ImageDraw, ImageFilter, ImageFont

SERIF_BOLD = "/usr/share/fonts/android/NotoSerif-Bold.ttf"
SERIF = "/usr/share/fonts/android/NotoSerif-Regular.ttf"
SERIF_ITALIC = "/usr/share/fonts/android/NotoSerif-Italic.ttf"
SANS = "/usr/share/fonts/opensans/OpenSans-Regular.ttf"
SANS_BOLD = "/usr/share/fonts/opensans/OpenSans-Bold.ttf"

WINE = (64, 14, 24)
WINE_DARK = (26, 8, 13)
BLACK = (11, 7, 8)
GOLD = (201, 164, 92)
GOLD_BRIGHT = (238, 205, 138)
GOLD_DIM = (126, 96, 52)
CREAM = (241, 227, 198)
BEIGE = (196, 172, 135)
BROWN = (46, 30, 20)


def font(path, size):
    return ImageFont.truetype(path, size)


def vgrad(w, h, top, bottom):
    img = Image.new("RGB", (1, h))
    px = img.load()
    for y in range(h):
        t = y / max(1, h - 1)
        px[0, y] = tuple(int(top[i] + (bottom[i] - top[i]) * t) for i in range(3))
    return img.resize((w, h))


def add_glow(img, center, radius, color, strength=1.0, blur=None):
    """Adiciona um brilho radial suave (screen blend)."""
    w, h = img.size
    glow = Image.new("RGB", (w, h), (0, 0, 0))
    d = ImageDraw.Draw(glow)
    cx, cy = center
    d.ellipse([cx - radius, cy - radius, cx + radius, cy + radius], fill=color)
    glow = glow.filter(ImageFilter.GaussianBlur(blur if blur is not None else radius * 0.55))
    base = img.convert("RGB")
    out = Image.new("RGB", (w, h))
    bp, gp, op = base.load(), glow.load(), out.load()
    for y in range(h):
        for x in range(w):
            b, g = bp[x, y], gp[x, y]
            op[x, y] = tuple(min(255, int(b[i] + g[i] * strength)) for i in range(3))
    return out


def add_vignette(img, strength=0.72):
    w, h = img.size
    mask = Image.new("L", (w, h), 0)
    d = ImageDraw.Draw(mask)
    d.ellipse([-w * 0.18, -h * 0.28, w * 1.18, h * 1.28], fill=255)
    mask = mask.filter(ImageFilter.GaussianBlur(min(w, h) * 0.16))
    dark = Image.new("RGB", (w, h), (4, 2, 3))
    return Image.composite(img, Image.blend(img, dark, strength), mask)


def add_grain(img, amount=9, seed=7):
    rnd = random.Random(seed)
    w, h = img.size
    noise = Image.new("L", (w, h))
    noise.putdata([rnd.randint(0, 255) for _ in range(w * h)])
    noise = noise.point(lambda v: 128 + (v - 128) * amount // 64)
    n = Image.merge("RGB", (noise, noise, noise))
    return Image.blend(img.convert("RGB"), Image.blend(img.convert("RGB"), n, 0.16), 0.5)


def spaced_width(draw, text, fnt, spacing):
    widths = [draw.textlength(ch, font=fnt) for ch in text]
    return sum(widths) + spacing * (len(text) - 1)


def draw_spaced(img, xy, text, fnt, fill, spacing=0.0, anchor="la", shadow=None):
    """Desenha texto com espacamento entre letras. anchor: la (esq/cima), ma (centro/cima)."""
    d = ImageDraw.Draw(img)
    total = spaced_width(d, text, fnt, spacing)
    x, y = xy
    if anchor == "ma":
        x = x - total / 2.0
    elif anchor == "ra":
        x = x - total
    for ch in text:
        if shadow:
            d.text((x + shadow[0], y + shadow[1]), ch, font=fnt, fill=shadow[2])
        d.text((x, y), ch, font=fnt, fill=fill)
        x += d.textlength(ch, font=fnt) + spacing
    return total


def diamond(d, cx, cy, r, fill=None, outline=None, width=2):
    d.polygon([(cx, cy - r), (cx + r, cy), (cx, cy + r), (cx - r, cy)], fill=fill, outline=outline, width=width)


def deco_divider(d, x0, x1, y, color=GOLD):
    d.line([(x0, y), (x1, y)], fill=color, width=2)
    mid = (x0 + x1) // 2
    diamond(d, mid, y, 7, fill=color)
    for dx in (-22, 22):
        diamond(d, mid + dx, y, 3, fill=color)


def label_strip(img, text, height=40, bg=(9, 5, 6), fg=GOLD_BRIGHT, size=17):
    w, h = img.size
    d = ImageDraw.Draw(img)
    d.rectangle([0, h - height, w, h], fill=bg)
    d.line([(0, h - height), (w, h - height)], fill=GOLD_DIM, width=2)
    f = font(SANS_BOLD, size)
    tw = spaced_width(d, text, f, 2.2)
    draw_spaced(img, ((w - tw) / 2, h - height + (height - size) / 2 - 2), text, f, fg, 2.2)
    return img


def frame(img, inset=26, color=GOLD_DIM):
    w, h = img.size
    d = ImageDraw.Draw(img)
    d.rectangle([inset, inset, w - inset, h - inset], outline=color, width=2)
    d.rectangle([inset + 8, inset + 8, w - inset - 8, h - inset - 8], outline=(92, 70, 40), width=1)
    for (cx, cy) in ((inset + 8, inset + 8), (w - inset - 8, inset + 8),
                     (inset + 8, h - inset - 8), (w - inset - 8, h - inset - 8)):
        diamond(d, cx, cy, 5, fill=color)
    return img


# ---------------------------------------------------------------------------
# Emblema (chaveiro art-deco) usado no logo e no banner
# ---------------------------------------------------------------------------
def draw_keyhole_emblem(img, cx, cy, r, rays=True):
    w, h = img.size
    overlay = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    d = ImageDraw.Draw(overlay)

    if rays:
        for i in range(36):
            a = math.radians(i * 10)
            r0, r1 = r * 1.22, r * (1.62 if i % 3 == 0 else 1.45)
            x0, y0 = cx + math.cos(a) * r0, cy + math.sin(a) * r0
            x1, y1 = cx + math.cos(a) * r1, cy + math.sin(a) * r1
            d.line([(x0, y0), (x1, y1)], fill=GOLD_DIM + (150 if i % 3 == 0 else 90,), width=3 if i % 3 == 0 else 2)

    # anel externo + anel interno
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=(20, 8, 11, 235), outline=GOLD + (255,), width=5)
    d.ellipse([cx - r * 0.9, cy - r * 0.9, cx + r * 0.9, cy + r * 0.9], outline=GOLD_DIM + (255,), width=2)

    # buraco da fechadura: circulo + trapezio
    kr = r * 0.30
    ky = cy - r * 0.12
    d.ellipse([cx - kr, ky - kr, cx + kr, ky + kr], fill=(8, 4, 5, 255), outline=GOLD_BRIGHT + (255,), width=4)
    trap = [(cx - kr * 0.52, ky + kr * 0.55), (cx + kr * 0.52, ky + kr * 0.55),
            (cx + kr * 0.95, cy + r * 0.60), (cx - kr * 0.95, cy + r * 0.60)]
    d.polygon(trap, fill=(8, 4, 5, 255), outline=GOLD_BRIGHT + (255,), width=4)

    # pequeno losango inferior e arcos decorativos
    diamond(d, cx, cy + r * 0.78, r * 0.06, fill=GOLD + (255,))
    for s in (-1, 1):
        d.arc([cx + s * r * 0.55 - r * 0.3, cy - r * 0.95, cx + s * r * 0.55 + r * 0.3, cy - r * 0.35],
              200, 340, fill=GOLD_DIM + (220,), width=3)

    if img.mode == "RGBA":
        img.alpha_composite(overlay)
    return img


def keyhole_glow(img, cx, cy, r, strength=0.5):
    """Brilho quente saindo do buraco da fechadura."""
    return add_glow(img, (cx, cy - r * 0.05), r * 0.75, (150, 96, 34), strength=strength, blur=r * 0.45)


# ---------------------------------------------------------------------------
# LOGO 512x512
# ---------------------------------------------------------------------------
def make_logo(out_path):
    S = 512
    img = vgrad(S, S, (30, 11, 15), (12, 7, 9)).convert("RGBA")
    img = keyhole_glow(img, 256, 214, 112, 0.55).convert("RGBA")
    frame(img, 18, GOLD_DIM)

    # raios e emblema
    draw_keyhole_emblem(img, 256, 206, 104, rays=True)

    # textos
    d = ImageDraw.Draw(img)
    deco_divider(d, 92, 420, 350, GOLD)
    draw_spaced(img, (256, 362), "HOTEL", font(SANS_BOLD, 21), GOLD_BRIGHT, 12.0, anchor="ma")
    draw_spaced(img, (256, 392), "VÉSPERA", font(SERIF_BOLD, 54), CREAM, 4.0, anchor="ma", shadow=(2, 2, (0, 0, 0)))
    draw_spaced(img, (256, 462), "PROJETO VÉSPERA · 1924—1979", font(SANS, 13), GOLD, 2.6, anchor="ma")
    img.convert("RGB").save(out_path, "PNG")
    return out_path


# ---------------------------------------------------------------------------
# BANNER 1600x640 e SOCIAL PREVIEW 1280x640
# ---------------------------------------------------------------------------
def make_banner(out_path, W=1600, H=640, compact=False):
    img = vgrad(W, H, (20, 8, 11), (9, 5, 6))
    # brilho quente a direita (emblema) e vinho a esquerda
    img = add_glow(img, (W * 0.80, H * 0.47), H * 0.42, (86, 30, 20), 0.75, blur=H * 0.25)
    img = add_glow(img, (W * 0.80, H * 0.45), H * 0.30, (128, 84, 30), 0.55, blur=H * 0.16)
    img = add_glow(img, (W * 0.12, H * 0.85), W * 0.25, (72, 14, 26), 0.55, blur=W * 0.12)

    # textura de hotel ao fundo: arcos repetidos bem discretos
    ov = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    d = ImageDraw.Draw(ov)
    for i in range(14):
        x = int(W * 0.50 + i * W * 0.045)
        d.arc([x - 26, 56, x + 26, 108], 180, 360, fill=GOLD_DIM + (46,), width=2)
        d.line([(x - 26, 82), (x - 26, H - 36)], fill=GOLD_DIM + (40,), width=2)
        d.line([(x + 26, 82), (x + 26, H - 36)], fill=GOLD_DIM + (40,), width=2)
    img = Image.alpha_composite(img.convert("RGBA"), ov).convert("RGB")
    img = img.convert("RGBA")

    # emblema a direita
    ex, ey, er = int(W * 0.80), int(H * 0.46), int(H * 0.27)
    draw_keyhole_emblem(img, ex, ey, er, rays=True)

    img = frame(img, 24, GOLD_DIM)

    # bloco de texto a esquerda
    left = 86 if W >= 1500 else 72
    top = 120
    draw_spaced(img, (left, top), "TERROR PSICOLÓGICO · SOBREVIVÊNCIA · 1998", font(SANS_BOLD, 17), GOLD_BRIGHT, 3.4)
    title_size = 112 if W >= 1500 else 96
    draw_spaced(img, (left + 4, top + 62), "HOTEL", font(SERIF_BOLD, title_size), CREAM, 18 if W >= 1500 else 14, shadow=(4, 4, (0, 0, 0)))
    draw_spaced(img, (left + 4, top + 62 + int(title_size * 1.02)), "VÉSPERA", font(SERIF_BOLD, title_size), CREAM, 8 if W >= 1500 else 6, shadow=(4, 4, (0, 0, 0)))
    dy = top + 62 + int(title_size * 2.12) + 8
    dd = ImageDraw.Draw(img)
    dd.line([(left + 6, dy), (left + (W * 0.5 if W >= 1500 else W * 0.43), dy)], fill=GOLD, width=2)
    diamond(dd, left + 6, dy, 6, fill=GOLD)
    draw_spaced(img, (left + 6, dy + 22), "Um hotel fechado em 1979.", font(SERIF_ITALIC, 31 if W >= 1500 else 27), BEIGE, 0.6)
    draw_spaced(img, (left + 6, dy + 64), "Uma reserva que nunca foi cancelada.", font(SERIF_ITALIC, 31 if W >= 1500 else 27), BEIGE, 0.6)
    draw_spaced(img, (left + 6, H - 96), "FASE 1 · ALPHA v0.1.0 · C++ / UNREAL ENGINE 5.4.4 · ANDROID & WINDOWS", font(SANS_BOLD, 13), GOLD, 2.2)
    draw_spaced(img, (left + 6, H - 68), "Banner ilustrativo — arte conceitual original, NÃO é captura de tela do jogo.", font(SANS, 12), (150, 128, 96), 0.8)

    img = add_vignette(img.convert("RGB"), 0.55)
    img = add_grain(img, 7, seed=11)
    img.save(out_path, "PNG")
    return out_path


# ---------------------------------------------------------------------------
# ARTE CONCEITUAL 1: Reception (1280x720)
# ---------------------------------------------------------------------------
def make_concept_reception(out_path):
    W, H = 1280, 720
    img = Image.new("RGB", (W, H), (16, 10, 8))
    d = ImageDraw.Draw(img)

    # teto e paredes em perspectiva (ponto de fuga central aprox. 640, 330)
    vx, vy = 640, 330
    # parede do fundo
    d.rectangle([360, 120, 920, 520], fill=(74, 56, 40))
    # parede esquerda
    d.polygon([(0, 0), (360, 120), (360, 520), (0, 720)], fill=(52, 37, 27))
    # parede direita
    d.polygon([(1280, 0), (920, 120), (920, 520), (1280, 720)], fill=(58, 41, 29))
    # teto
    d.polygon([(0, 0), (1280, 0), (920, 120), (360, 120)], fill=(30, 20, 16))
    # piso
    d.polygon([(0, 720), (360, 520), (920, 520), (1280, 720)], fill=(39, 23, 14))

    # rodape / faixa dourada na parede do fundo
    d.rectangle([360, 500, 920, 520], fill=(52, 34, 22))
    d.line([(360, 500), (920, 500)], fill=GOLD_DIM, width=2)

    # tapete vinho em perspectiva com borda dourada
    d.polygon([(170, 720), (430, 540), (850, 540), (1110, 720)], fill=(46, 10, 16))
    d.polygon([(215, 720), (448, 552), (832, 552), (1065, 720)], outline=GOLD_DIM, width=4)
    d.polygon([(250, 720), (464, 562), (816, 562), (1030, 720)], outline=(94, 66, 34), width=2)

    # detalhes art-deco na parede do fundo (arcos e lambril)
    for i, x in enumerate(range(410, 880, 84)):
        d.rectangle([x, 260, x + 54, 500], outline=(124, 94, 58), width=1)
        d.arc([x + 4, 224, x + 50, 292], 180, 360, fill=(142, 108, 64), width=2)
        d.rectangle([x + 10, 292, x + 44, 470], fill=(64, 46, 32))
        d.line([(x + 27, 300), (x + 27, 470)], fill=(36, 24, 16), width=2)

    # porta de entrada simbolica na parede do fundo
    d.rectangle([600, 300, 680, 520], fill=(30, 18, 12), outline=(96, 68, 36), width=3)
    d.rectangle([614, 318, 666, 398], outline=GOLD_DIM, width=2)
    d.rectangle([614, 410, 666, 500], outline=GOLD_DIM, width=2)
    diamond(d, 640, 370, 9, fill=GOLD)

    # balcao de recepcao a direita (frente + tampo)
    d.polygon([(760, 430), (1090, 400), (1090, 640), (760, 560)], fill=(36, 22, 14))
    d.polygon([(752, 420), (1096, 392), (1112, 408), (766, 442)], fill=(92, 62, 36))
    # paineis do balcao
    for k in range(5):
        x = 790 + k * 58
        top_y = 452 - k * 5
        bot_y = 600 - k * 7
        d.polygon([(x, top_y), (x + 44, top_y - 4), (x + 44, bot_y - 6), (x, bot_y)], outline=(112, 80, 44), width=2)
    # faixa dourada no balcao
    d.line([(760, 560), (1090, 636)], fill=GOLD_DIM, width=3)

    # sino de latao e livro sobre o tampo
    d.ellipse([928, 394, 960, 410], fill=(186, 140, 62))
    d.ellipse([942, 384, 948, 392], fill=(214, 172, 90))
    d.polygon([(980, 400), (1030, 394), (1040, 410), (988, 418)], fill=(24, 40, 32))

    # bilhete de boas-vindas no tampo (perto de 880, 404), com spotlight
    d.polygon([(858, 398), (900, 394), (912, 410), (868, 414)], fill=CREAM)
    d.polygon([(862, 400), (898, 396), (908, 408), (870, 412)], outline=(120, 96, 70), width=1)
    d.ellipse([884, 404, 894, 411], fill=(126, 22, 30))

    # luzes: 4 fontes (lobby central, preenchimento do balcao, spot do bilhete, entrada)
    img = add_glow(img, (540, 200), 190, (128, 92, 46), 0.70, blur=90)      # lobby central
    img = add_glow(img, (930, 392), 150, (150, 100, 42), 0.72, blur=70)     # balcao
    img = add_glow(img, (884, 402), 95, (190, 140, 64), 0.95, blur=42)      # spot do bilhete
    img = add_glow(img, (160, 120), 150, (104, 78, 44), 0.45, blur=80)      # entrada
    d = ImageDraw.Draw(img)

    # luminarias suspensas (varões, cumbucas)
    for (lx, ly) in ((540, 84), (930, 76)):
        d.line([(lx, 0), (lx, ly - 26)], fill=(40, 28, 18), width=4)
        d.polygon([(lx - 42, ly - 12), (lx + 42, ly - 12), (lx + 28, ly + 12), (lx - 28, ly + 12)], fill=(170, 122, 52))
        d.ellipse([lx - 34, ly + 2, lx + 34, ly + 24], fill=(240, 198, 112))
    # arandela da entrada
    d.ellipse([146, 132, 176, 166], fill=(206, 158, 80))
    diamond(d, 161, 122, 6, fill=GOLD_DIM)

    # pilastras e feixes de teto
    d.polygon([(250, 40), (286, 62), (286, 600), (250, 640)], fill=(34, 22, 15))
    d.polygon([(1000, 56), (1036, 36), (1036, 640), (1000, 604)], fill=(36, 24, 16))
    d.polygon([(130, 0), (170, 0), (330, 104), (300, 112)], fill=(24, 16, 12))
    d.polygon([(1150, 0), (1110, 0), (950, 104), (980, 112)], fill=(24, 16, 12))

    img = add_vignette(img, 0.80)
    img = add_grain(img, 12, seed=3)
    label_strip(img, "ARTE CONCEITUAL — RECEPÇÃO PROVISÓRIA (ILUSTRAÇÃO ORIGINAL, NÃO É CAPTURA DE TELA)", height=40, size=16)
    img.save(out_path, "PNG")
    return out_path


# ---------------------------------------------------------------------------
# ARTE CONCEITUAL 2: o bilhete (1280x720)
# ---------------------------------------------------------------------------
def make_concept_note(out_path):
    W, H = 1280, 720
    img = Image.new("RGB", (W, H), (24, 14, 9))
    d = ImageDraw.Draw(img)
    # tampo de madeira escura com veios
    for i in range(26):
        y = int(i * H / 26) + 9
        shade = 26 + (i % 4) * 5
        d.line([(0, y), (W, y + 14)], fill=(shade + 14, shade, shade - 8), width=7)
    d.rectangle([0, 0, W, 58], fill=(18, 10, 7))
    d.line([(0, 58), (W, 58)], fill=GOLD_DIM, width=2)
    draw_spaced(img, (46, 18), "RECEPÇÃO · BALCÃO PRINCIPAL · HOTEL VÉSPERA", font(SANS_BOLD, 17), GOLD, 3.0)

    # luz quente do spot
    img = add_glow(img, (640, 350), 360, (150, 104, 46), 0.55, blur=190)
    d = ImageDraw.Draw(img)

    # base escura (blotter) e folha de papel levemente rotacionada (desenhada em camada)
    d.rectangle([322, 168, 958, 584], fill=(16, 10, 8))

    paper = Image.new("RGBA", (660, 420), (0, 0, 0, 0))
    pd = ImageDraw.Draw(paper)
    pd.rectangle([6, 6, 654, 414], fill=(236, 222, 188, 255))
    pd.rectangle([22, 22, 638, 398], outline=(178, 152, 112, 255), width=2)
    pd.rectangle([30, 30, 630, 390], outline=(198, 174, 136, 255), width=1)
    # cantos dobrados
    pd.polygon([(654, 6), (654, 46), (614, 6)], fill=(214, 198, 162, 255))
    paper = paper.rotate(-4.2, resample=Image.BICUBIC, expand=True)
    p = ImageDraw.Draw(paper)
    # texto do bilhete (conteudo real do codigo)
    pw, ph = paper.size
    draw_spaced(paper, (pw / 2, 66), "Bem-vindo de volta, senhor.", font(SERIF_ITALIC, 38), (54, 34, 22), 0.4, anchor="ma")
    pd2 = ImageDraw.Draw(paper)
    pd2.line([(pw / 2 - 190, 132), (pw / 2 + 190, 132)], fill=(120, 92, 64), width=2)
    diamond(pd2, pw // 2, 132, 5, fill=(120, 92, 64))
    draw_spaced(paper, (pw / 2, 162), "Seu quarto continua reservado.", font(SERIF_ITALIC, 38), (54, 34, 22), 0.4, anchor="ma")
    # linhas de "caligrafia" discretas
    for i in range(3):
        y = 250 + i * 30
        pd2.line([(pw / 2 - 170, y), (pw / 2 + 150 - i * 34, y)], fill=(150, 128, 98), width=3)
    # selo de lacre carmesim
    pd2.ellipse([pw - 182, ph - 160, pw - 98, ph - 76], fill=(116, 20, 30), outline=(72, 10, 16), width=4)
    diamond(pd2, pw - 140, ph - 118, 16, fill=(150, 34, 44))
    img.paste(paper, (640 - pw // 2, 370 - ph // 2), paper)

    # realce de luz sobre o papel
    img = add_glow(img, (640, 230), 250, (70, 50, 22), 0.35, blur=150)
    img = add_vignette(img, 0.80)
    img = add_grain(img, 10, seed=5)
    label_strip(img, "ARTE CONCEITUAL — BILHETE DE BOAS-VINDAS (TEXTO REAL DO CÓDIGO; ILUSTRAÇÃO, NÃO CAPTURA DE TELA)", height=40, size=15)
    img.save(out_path, "PNG")
    return out_path


# ---------------------------------------------------------------------------
# ARTE CONCEITUAL 3: personagens planejados (1280x720)
# ---------------------------------------------------------------------------
def silhouette(img, d, base_x, base_y, scale, kind):
    """Silhuetas estilizadas (nao sao modelos 3D nem capturas)."""
    s = scale
    ink = (10, 6, 7)
    if kind == "elias":
        # recepcionista alto e esguio, atras de um balcao
        d.ellipse([base_x - 26 * s, base_y - 268 * s, base_x + 26 * s, base_y - 212 * s], fill=ink)
        d.polygon([(base_x - 44 * s, base_y - 206 * s), (base_x + 44 * s, base_y - 206 * s), (base_x + 58 * s, base_y - 60 * s), (base_x - 58 * s, base_y - 60 * s)], fill=ink)
        d.polygon([(base_x - 14 * s, base_y - 206 * s), (base_x + 14 * s, base_y - 206 * s), (base_x, base_y - 168 * s)], fill=(196, 162, 100))
        d.rectangle([base_x - 96 * s, base_y - 64 * s, base_x + 96 * s, base_y - 34 * s], fill=(28, 17, 11))
        d.polygon([(base_x - 86 * s, base_y - 34 * s), (base_x + 86 * s, base_y - 34 * s), (base_x + 86 * s, base_y), (base_x - 86 * s, base_y)], fill=(36, 22, 13))
        d.ellipse([base_x + 42 * s, base_y - 82 * s, base_x + 72 * s, base_y - 62 * s], fill=(170, 126, 58))
    elif kind == "helena":
        # camareira com carrinho de limpeza
        d.ellipse([base_x - 22 * s, base_y - 246 * s, base_x + 22 * s, base_y - 198 * s], fill=ink)
        d.ellipse([base_x - 30 * s, base_y - 252 * s, base_x + 30 * s, base_y - 220 * s], outline=(120, 92, 58), width=3)
        d.polygon([(base_x - 38 * s, base_y - 194 * s), (base_x + 38 * s, base_y - 194 * s), (base_x + 62 * s, base_y - 78 * s), (base_x - 62 * s, base_y - 78 * s)], fill=ink)
        d.rectangle([base_x - 58 * s, base_y - 78 * s, base_x + 58 * s, base_y - 22 * s], fill=ink)
        d.line([(base_x - 20 * s, base_y - 22 * s), (base_x - 26 * s, base_y)], fill=ink, width=12)
        d.line([(base_x + 20 * s, base_y - 22 * s), (base_x + 26 * s, base_y)], fill=ink, width=12)
        # carrinho
        cx = base_x + 96 * s
        d.rectangle([cx - 46 * s, base_y - 120 * s, cx + 46 * s, base_y - 70 * s], fill=(22, 14, 10))
        d.polygon([(cx - 40 * s, base_y - 120 * s), (cx - 28 * s, base_y - 158 * s), (cx + 28 * s, base_y - 158 * s), (cx + 40 * s, base_y - 120 * s)], fill=(240, 228, 200))
        d.line([(cx - 40 * s, base_y - 70 * s), (cx - 40 * s, base_y - 14 * s)], fill=(52, 34, 20), width=6)
        d.line([(cx + 40 * s, base_y - 70 * s), (cx + 40 * s, base_y - 14 * s)], fill=(52, 34, 20), width=6)
        d.ellipse([cx - 50 * s, base_y - 22 * s, cx - 28 * s, base_y + 2 * s], fill=ink)
        d.ellipse([cx + 28 * s, base_y - 22 * s, cx + 50 * s, base_y + 2 * s], fill=ink)
    elif kind == "artur":
        # porta do elevador atras da crianca, com indicador 13
        ex = base_x - 4 * s
        d.rectangle([ex - 46 * s, base_y - 250 * s, ex + 46 * s, base_y], fill=(22, 14, 10), outline=(112, 82, 46), width=3)
        d.line([(ex, base_y - 250 * s), (ex, base_y)], fill=(70, 50, 28), width=3)
        d.rectangle([ex - 15 * s, base_y - 226 * s, ex + 15 * s, base_y - 204 * s], fill=(30, 10, 12), outline=GOLD, width=2)
        num_font = font(SANS_BOLD, 15)
        num_w = spaced_width(d, "13", num_font, 1.5)
        draw_spaced(img, (ex - num_w / 2, base_y - 223 * s), "13", num_font, GOLD_BRIGHT, 1.5)
        # crianca pequena em primeiro plano
        kx = base_x + 22 * s
        d.ellipse([kx - 19 * s, base_y - 148 * s, kx + 19 * s, base_y - 108 * s], fill=ink)
        d.polygon([(kx - 27 * s, base_y - 104 * s), (kx + 27 * s, base_y - 104 * s), (kx + 24 * s, base_y - 48 * s), (kx - 24 * s, base_y - 48 * s)], fill=ink)
        d.line([(kx - 11 * s, base_y - 48 * s), (kx - 13 * s, base_y)], fill=ink, width=10)
        d.line([(kx + 11 * s, base_y - 48 * s), (kx + 13 * s, base_y)], fill=ink, width=10)
    elif kind == "hospede":
        # hospede de terno antigo, figura larga
        d.ellipse([base_x - 28 * s, base_y - 266 * s, base_x + 28 * s, base_y - 214 * s], fill=ink)
        d.polygon([(base_x - 56 * s, base_y - 210 * s), (base_x + 56 * s, base_y - 210 * s), (base_x + 66 * s, base_y - 66 * s), (base_x - 66 * s, base_y - 66 * s)], fill=ink)
        d.line([(base_x, base_y - 206 * s), (base_x, base_y - 92 * s)], fill=(92, 26, 32), width=4)
        d.polygon([(base_x - 12 * s, base_y - 206 * s), (base_x + 12 * s, base_y - 206 * s), (base_x, base_y - 168 * s)], fill=(226, 214, 188))
        d.polygon([(base_x - 14 * s, base_y - 206 * s), (base_x, base_y - 174 * s), (base_x - 6 * s, base_y - 190 * s)], fill=(8, 5, 6))
        d.polygon([(base_x + 14 * s, base_y - 206 * s), (base_x, base_y - 174 * s), (base_x + 6 * s, base_y - 190 * s)], fill=(8, 5, 6))
        d.rectangle([base_x - 60 * s, base_y - 66 * s, base_x - 14 * s, base_y], fill=ink)
        d.rectangle([base_x + 14 * s, base_y - 66 * s, base_x + 60 * s, base_y], fill=ink)


def make_concept_characters(out_path):
    W, H = 1280, 720
    img = vgrad(W, H, (20, 9, 12), (9, 5, 6)).convert("RGBA")
    d = ImageDraw.Draw(img)
    frame(img, 22, GOLD_DIM)
    draw_spaced(img, (W // 2, 38), "FIGURAS DO HOTEL VÉSPERA", font(SERIF_BOLD, 36), CREAM, 3.0, anchor="ma", shadow=(2, 2, (0, 0, 0)))
    draw_spaced(img, (W // 2, 88), "ARTE CONCEITUAL — PERSONAGENS PLANEJADOS (FASES FUTURAS; AINDA NÃO IMPLEMENTADOS NO JOGO)", font(SANS_BOLD, 12), GOLD, 2.2, anchor="ma")

    chars = [
        ("elias", "ELIAS", "Recepcionista", "Sino do balcão · Fase 3"),
        ("helena", "HELENA", "Camareira", "Carrinho e corredor de serviço · Fase 3"),
        ("artur", "ARTUR", "A criança do elevador", "13º andar · Fase 3"),
        ("hospede", "HÓSPEDE", "O hóspede de terno antigo", "Convencer o jogador a sair · Fase 3"),
    ]
    panel_w, gap = 276, 18
    x0 = (W - (panel_w * 4 + gap * 3)) // 2
    base_y = 556
    for i, (kind, name, role, hint) in enumerate(chars):
        px = x0 + i * (panel_w + gap)
        # painel em arco
        top, bottom = 136, 578
        d.rectangle([px, top + 60, px + panel_w, bottom], fill=(24, 12, 15, 255), outline=GOLD_DIM, width=2)
        d.pieslice([px, top, px + panel_w, top + 120], 180, 360, fill=(24, 12, 15, 255), outline=GOLD_DIM, width=2)
        d.line([(px + 8, top + 60), (px + panel_w - 8, top + 60)], fill=(24, 12, 15), width=10)
        # piso do painel
        d.rectangle([px + 12, base_y, px + panel_w - 12, bottom - 8], fill=(16, 9, 10, 255))
        # brilho de cena
        cx = px + panel_w // 2 + (-22 if kind == "helena" else (0 if kind == "artur" else 0))
        img2 = add_glow(img.convert("RGB"), (px + panel_w // 2, base_y - 120), 115, (104, 70, 32), 0.34, blur=80).convert("RGBA")
        img = img2
        d = ImageDraw.Draw(img)
        silhouette(img, d, cx, base_y, 1.0, kind)
        # nomes
        draw_spaced(img, (px + panel_w // 2, 594), name, font(SERIF_BOLD, 25), GOLD_BRIGHT, 2.5, anchor="ma")
        draw_spaced(img, (px + panel_w // 2, 629), role, font(SANS_BOLD, 12), CREAM, 0.6, anchor="ma")
        draw_spaced(img, (px + panel_w // 2, 650), hint, font(SANS, 11), (156, 132, 100), 0.3, anchor="ma")

    label_strip(img.convert("RGB"), "ARTE CONCEITUAL — PERSONAGENS PLANEJADOS (SILHUETAS ILUSTRATIVAS; NÃO SÃO MODELOS OU CAPTURAS DO JOGO)", height=34, size=13)
    out = add_vignette(img.convert("RGB"), 0.6)
    out = add_grain(out, 7, seed=9)
    out.save(out_path, "PNG")
    return out_path


def main():
    out_root = sys.argv[1] if len(sys.argv) > 1 else "docs/images"
    conc = os.path.join(out_root, "conceituais")
    os.makedirs(conc, exist_ok=True)
    print(make_logo(os.path.join(out_root, "logo.png")))
    print(make_banner(os.path.join(out_root, "banner.png"), 1600, 640))
    print(make_banner(os.path.join(out_root, "social_preview.png"), 1280, 640))
    print(make_concept_reception(os.path.join(conc, "recepcao_conceitual.png")))
    print(make_concept_note(os.path.join(conc, "bilhete_conceitual.png")))
    print(make_concept_characters(os.path.join(conc, "personagens_conceitual.png")))


if __name__ == "__main__":
    main()
