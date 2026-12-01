import qrcode
from PIL import Image

url = input("Enter URL: ")

qr = qrcode.QRCode(
    version=None,
    error_correction=qrcode.constants.ERROR_CORRECT_H,
    box_size=20,
    border=4
)

qr.add_data(url)
qr.make(fit=True)

qr_image = qr.make_image(fill_color="black", back_color="white").convert("RGB")

width, height = qr_image.size

start_color = (0, 40, 120)
end_color = (0, 200, 255)

gradient = Image.new("RGB", (width, height))

for y in range(height):
    ratio = y / max(height - 1, 1)

    r = int(start_color[0] + (end_color[0] - start_color[0]) * ratio)
    g = int(start_color[1] + (end_color[1] - start_color[1]) * ratio)
    b = int(start_color[2] + (end_color[2] - start_color[2]) * ratio)

    for x in range(width):
        gradient.putpixel((x, y), (r, g, b))

qr_pixels = qr_image.load()
gradient_pixels = gradient.load()

for y in range(height):
    for x in range(width):
        if qr_pixels[x, y] == (0, 0, 0):
            qr_image.putpixel((x, y), gradient_pixels[x, y])

qr_image.save("qrcode.png")

print("\nQR Code generated successfully!")
print("Saved as: qrcode.png")