import os
import qrcode
from PIL import Image, ImageDraw, ImageFont

PROJECTS_URL = "https://github.com/Pavank5214/iot-project-kit/tree/main/projects"
OUTPUT_PATH = os.path.join("assets", "qr-code.png")


def get_font(size: int, bold: bool = False, mono: bool = False) -> ImageFont.FreeTypeFont:
    win_fonts = r"C:\Windows\Fonts"
    if mono:
        font_file = "consolab.ttf" if bold else "consola.ttf"
    else:
        font_file = "segoeuib.ttf" if bold else "segoeui.ttf"
    try:
        return ImageFont.truetype(os.path.join(win_fonts, font_file), size)
    except OSError:
        return ImageFont.load_default()


def generate_qr_card() -> None:
    os.makedirs("assets", exist_ok=True)

    width, height = 900, 1140
    img = Image.new("RGB", (width, height), "#071426")
    draw = ImageDraw.Draw(img)

    # Outer border & subtle top accent strip
    draw.rounded_rectangle(
        [18, 18, width - 18, height - 18],
        radius=28,
        fill="#0b1b34",
        outline="#22d3ee",
        width=4,
    )
    draw.rounded_rectangle(
        [18, 18, width - 18, 155],
        radius=28,
        fill="#0f2547",
    )
    draw.rectangle([18, 120, width - 18, 155], fill="#0f2547")
    draw.line([(20, 155), (width - 20, 155)], fill="#22d3ee", width=3)

    # Header text
    f_title = get_font(46, bold=True)
    f_sub = get_font(22, bold=False)
    draw.text((width // 2, 68), "IoT LEARNING KIT", fill="#ffffff", anchor="mm", font=f_title)
    draw.text((width // 2, 118), "Arduino Uno + ESP32  •  50 Real Projects", fill="#38bdf8", anchor="mm", font=f_sub)

    # Generate high-contrast QR code pointing to /tree/main/projects
    qr = qrcode.QRCode(
        version=None,
        error_correction=qrcode.constants.ERROR_CORRECT_H,
        box_size=16,
        border=3,
    )
    qr.add_data(PROJECTS_URL)
    qr.make(fit=True)
    qr_img = qr.make_image(fill_color="#071426", back_color="#ffffff").convert("RGBA")

    # White QR container
    mount_size = 660
    mount_x = (width - mount_size) // 2
    mount_y = 195
    draw.rounded_rectangle(
        [mount_x, mount_y, mount_x + mount_size, mount_y + mount_size],
        radius=24,
        fill="#ffffff",
    )
    qr_resized = qr_img.resize((620, 620), Image.Resampling.NEAREST)
    img.paste(qr_resized, (mount_x + 20, mount_y + 20), qr_resized)

    # Scan CTA & URL footer
    f_cta = get_font(30, bold=True)
    f_desc = get_font(21, bold=False)
    f_url = get_font(19, bold=True, mono=True)

    draw.text((width // 2, 910), "SCAN TO OPEN ALL 50 PROJECTS", fill="#facc15", anchor="mm", font=f_cta)
    draw.text(
        (width // 2, 955),
        "Direct link to circuit diagrams, Arduino sketches & guides",
        fill="#cbd5e1",
        anchor="mm",
        font=f_desc,
    )

    draw.rounded_rectangle(
        [60, 995, width - 60, 1065],
        radius=14,
        fill="#071426",
        outline="#1e3a5f",
        width=2,
    )
    draw.text(
        (width // 2, 1030),
        "github.com/Pavank5214/iot-project-kit/tree/main/projects",
        fill="#38bdf8",
        anchor="mm",
        font=f_url,
    )

    img.save(OUTPUT_PATH, "PNG", quality=95)
    print(f"Generated {OUTPUT_PATH} -> {PROJECTS_URL}")


if __name__ == "__main__":
    generate_qr_card()
