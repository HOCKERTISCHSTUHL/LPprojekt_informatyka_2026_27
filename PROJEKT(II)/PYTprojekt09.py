import sys
from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout, QSlider, QLabel, QHBoxLayout
from PyQt5.QtCore import Qt, QRectF, QPointF
from PyQt5.QtGui import QPainter, QColor, QBrush, QPen, QPainterPath


class Zbiornik(QWidget):
    def __init__(self, parent=None):
        super().__init__(parent)
        # Minimalny rozmiar, aby rysunek sie zmiescil
        self.setMinimumSize(300, 400)

        # --- Parametry Geometryczne ---
        self.top_trapez_h = 60   # Wysokosc gornego trapezu
        self.rect_h = 200        # Wysokosc srodka
        self.bot_trapez_h = 60   # Wysokosc dolnego trapezu

        self.width_top = 200     # Szerokosc wlotu
        self.width_mid = 140     # Szerokosc srodka
        self.width_bot = 40      # Szerokosc wylotu

        # Calkowita wysokosc "uzyteczna" zbiornika
        self.total_tank_height = self.top_trapez_h + self.rect_h + self.bot_trapez_h

        # Stan poczatkowy
        self._poziom = 0.5  # 50% (wartosc od 0.0 do 1.0)

        # Pozycja rysowania wewnatrz widgetu
        self.draw_x = 50
        self.draw_y = 50

    def setPoziom(self, poziom):
        """Ustawia poziom cieczy (0.0 - 1.0) i odswieza widok."""
        self._poziom = max(0.0, min(1.0, poziom))
        self.update()  # Wymus przerysowanie (wywolaj paintEvent)

    def setPolozenie(self, x, y):
        """Ustawia pozycje zbiornika wewnatrz widgetu."""
        self.draw_x = x
        self.draw_y = y
        self.update()

    def getPoziom(self):
        """Zwraca aktualny poziom cieczy."""
        return self._poziom

    def paintEvent(self, event):
        painter = QPainter(self)
        painter.setRenderHint(QPainter.Antialiasing)

        # 1. Obliczamy punkty wzgledem draw_x i draw_y
        cx = self.draw_x + (self.width_top / 2)
        start_y = self.draw_y

        # 2. Definiujemy ksztalt zbiornika (sciezka)
        path = QPainterPath()

        # Punkty kluczowe
        p1_tl = QPointF(cx - self.width_top/2, start_y)
        p1_tr = QPointF(cx + self.width_top/2, start_y)
        p2_ml = QPointF(cx - self.width_mid/2, start_y + self.top_trapez_h)
        p2_mr = QPointF(cx + self.width_mid/2, start_y + self.top_trapez_h)
        p3_bl = QPointF(cx - self.width_mid/2, start_y + self.top_trapez_h + self.rect_h)
        p3_br = QPointF(cx + self.width_mid/2, start_y + self.top_trapez_h + self.rect_h)
        p4_bl = QPointF(cx - self.width_bot/2, start_y + self.total_tank_height)
        p4_br = QPointF(cx + self.width_bot/2, start_y + self.total_tank_height)

        # Budowanie sciezki (Laczenie punktow)
        path.moveTo(p1_tl)
        path.lineTo(p1_tr); path.lineTo(p2_mr); path.lineTo(p3_br)
        path.lineTo(p4_br); path.lineTo(p4_bl); path.lineTo(p3_bl)
        path.lineTo(p2_ml); path.lineTo(p1_tl)
        path.closeSubpath()

        # 3. Rysowanie CIECZY (z maskowaniem)
        painter.save()  # Zapisz stan malarza
        painter.setClipPath(path)  # Ustaw maske przycinania

        liquid_height_px = self.total_tank_height * self._poziom

        rect_liquid = QRectF(
            cx - self.width_top/2,  # X (szeroki zapas)
            start_y + self.total_tank_height - liquid_height_px,  # Y poczatku cieczy
            self.width_top,         # Szerokosc
            liquid_height_px        # Wysokosc
        )

        # Rysujemy prostokat, ktory zostanie przyciety do ksztaltu sciezki
        painter.fillRect(rect_liquid, QColor(0, 120, 255, 180))
        painter.restore()  # Usun maskowanie

        # 4. Rysowanie OBRYSU (Ramki) na wierzchu
        pen = QPen(Qt.gray, 4)
        painter.setPen(pen)
        painter.setBrush(Qt.NoBrush)
        painter.drawPath(path)


class MainWindow(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("Laboratorium: Zbiornik PyQt")
        self.resize(700, 600)

        # Glowny uklad pionowy
        layout = QVBoxLayout()
        self.setLayout(layout)

        # 1. Uklad poziomy na dwa zbiorniki obok siebie
        layout_zbiorniki = QHBoxLayout()

        self.zbiornik1 = Zbiornik()
        # Ustawiamy ciemne tlo dla kontrastu
        self.zbiornik1.setStyleSheet("background-color: #222;")
        self.zbiornik1.setPolozenie(30, 30)
        layout_zbiorniki.addWidget(self.zbiornik1)

        self.zbiornik2 = Zbiornik()
        self.zbiornik2.setStyleSheet("background-color: #222;")
        self.zbiornik2.setPolozenie(70, 60)
        layout_zbiorniki.addWidget(self.zbiornik2)

        layout.addLayout(layout_zbiorniki)

        # 2. Suwak do sterowania poziomem (zbiornik 1)
        self.slider = QSlider(Qt.Horizontal)
        self.slider.setRange(0, 100)
        self.slider.setValue(50)
        self.slider.valueChanged.connect(self.zmien_poziom)
        layout.addWidget(self.slider)

        # 3. Etykieta informacyjna (zbiornik 1)
        self.label = QLabel("Poziom 1: 50%")
        self.label.setAlignment(Qt.AlignCenter)
        layout.addWidget(self.label)

        # 4. Drugi suwak do sterowania poziomem (zbiornik 2)
        self.slider2 = QSlider(Qt.Horizontal)
        self.slider2.setRange(0, 100)
        self.slider2.setValue(50)
        self.slider2.valueChanged.connect(self.zmien_poziom2)
        layout.addWidget(self.slider2)

        # 5. Druga etykieta informacyjna (zbiornik 2)
        self.label2 = QLabel("Poziom 2: 50%")
        self.label2.setAlignment(Qt.AlignCenter)
        layout.addWidget(self.label2)

    def zmien_poziom(self, value):
        # Przeliczamy 0-100 na float 0.0-1.0
        poziom_float = value / 100.0
        self.zbiornik1.setPoziom(poziom_float)
        self.label.setText(f"Poziom 1: {value}%")

    def zmien_poziom2(self, value):
        # Przeliczamy 0-100 na float 0.0-1.0
        poziom_float = value / 100.0
        self.zbiornik2.setPoziom(poziom_float)
        self.label2.setText(f"Poziom 2: {value}%")


if __name__ == '__main__':
    app = QApplication(sys.argv)
    window = MainWindow()
    window.show()
    sys.exit(app.exec_())
