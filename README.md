# Projective geometry

Four C++ calculators accompany my Geometry III materials at Sofia University. Try projecting a point onto a plane, then change the projection center to see how the homogeneous coordinates change.

## C++17 calculators

The [course notes](geometry-3-study-material/geometry-chapter-3.pdf), [worked problems](geometry-3-problems-and-solutions/problems.md), [summary](geometry-3-summary/geometry-summary-and-tips.md) and [sample exam](Written-Exam/Written-Exam-Example-Problems.pdf) are in Bulgarian. The four [calculators](computation-tools/) have English prompts.

From the repository root, use GNU Make and a C++17 compiler. Only the tests require Python 3.

```sh
make
make check
printf '0 0 1 1  0 0 1 0  2 4 -1 1\n' | build/bin/central-projection-calculator
```

This projects **(2, 4, −1)** from **(0, 0, 1)** onto **z = 0**. The result `[ 2, 4, 0, 2 ]` represents **(1, 2, 0)** after division by the last coordinate. A nonzero vector ending in zero represents a point at infinity. Projection at the center is undefined.

| Executable in `build/bin/` | Input |
| --- | --- |
| `central-projection-calculator` | Center, plane, then point. Use four homogeneous coordinates for each point and four coefficients for the plane. |
| `central-projection-matrix-calculator` | Center and plane only. Prints the 4 × 4 projection matrix. |
| `inverse-matrix-calculator` | Dimension from 1 to 1024, then entries in row order. Uses scaled partial pivoting. |
| `quaternion-multiplication` | Run the built-in example or supply eight command-line arguments in the order `w1 x1 y1 z1 w2 x2 y2 z2`. |

For example, `build/bin/quaternion-multiplication 0 1 0 0 0 0 1 0` computes **ij = k**. Reverse the two groups of four to get **ji = −k**.

## Course guide in Bulgarian

## 🎯 Цел

Липсва достъпна онлайн информация по тези теми. Поради тази липса реших да създам този ресурс, за да помогна на студентите да разберат материала по-добре. Целта е да се предоставят ясни обяснения, структурирани записки и полезни примери, които да направят ученето по-лесно и по-достъпно.

## 📚 Съдържание

- 🔹 **Безкрайни елементи и хомогенни координати**
  - Хомогенни координати в равнината 
  - Безкрайни елементи в равнината. Разширена евклидова равнина  
  - Хомогенни координати в пространството
  - Безкрайни елементи в пространството. Разширено евклидово пространство.
  - Линейни трансформации на **E₂⋆**
  - Линейни трансформации на **E₃⋆**. Централно проектиране

- 🔹 **Афинни и ортогонални трансформации в равнината**
  - Класификация на еднаквостите в равнината   

- 🔹 **Афинни и ортогонални трансформации в пространството**
  - Класификация на еднаквостите в пространството   

- 🔹 **Представяне на ротациите в пространството чрез кватерниони**

---

## 🧩 Как това repository ще ви помогне?

- ✨ Ще разберете силата на хомогенните координати;
- ✨ Ще си пречупите мозъка, така че да виждате "хубавото" зад "помията";
- ✨ Ще си припомните някои неща от Линейната Алгебра, която е изключително мощен инструмент както за Геометрията, така и за много други предмети;
- ✨ Ще можете да обвържете новите знания с реалния живот;
- ✨ Ще можете да решавате задачи с little to no проблеми;
- ✨ Ще сте по-навътре в теорията, което е от съществено значение. Ако се затрудните с дадена задача, ще познавате теоретичната основа зад нея и ще ви бъде по-лесно да свържете условието с подходящ метод или идея.

---

## ❓ Защо точно разширените евклидови пространства?

> Сравнение между евклидовата равнина **E₂** и разширената евклидова равнина **E₂⋆**

| Критерий | E₂ | E₂⋆ |
|:---------|:-------------|:--------------------------|
| 📍 Координати | Използват се обикновени координати от вида `(x, y)` | Използват се хомогенни координати от вида `(x, y, t)` |
| 🔹 Точки | Описват се само крайните точки в равнината | Описват се както крайни, така и безкрайни елементи |
| ♾️ Безкрайни елементи | Не са част от пространството | Добавят се безкрайни точки и безкрайна права |
| 🔁 Афинни трансформации | Нелинейни в пространството | Линейни в пространството |
| 🧮 Неподвижни елементи | Търсенето на неподвижни елементи под действие на афинните трансформации е сравнително по-трудно | Търсенето на неподвижни елементи под действие на афинните трансформации е логичен и последователен template, чрез който можем да си изведем информация за неподвижните елементи на трансформациите в нехомогенни координати |
| 🔘 Принцип на дуалност | Не се проявява естествено в класическата евклидова равнина | Позволява симетрично разглеждане на точки и прави чрез хомогенни координати и релацията "инцидентност"|
| 🧭 Геометрична пълнота | По-интуитивно за класическа евклидова геометрия | По-удобно за проективна и компютърна геометрия |
| ✅ Предимства | По-просто и по-интуитивно пространство | Унифицира точки, прави, безкрайни елементи и трансформации |
| ⚠️ Недостатъци | Не описва естествено безкрайни елементи, дуалност и общо матрично представяне на афинните трансформации | По-абстрактно и изисква работа с хомогенни координати |

---
