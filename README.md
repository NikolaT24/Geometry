<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f2027,50:203a43,100:2c5364&height=220&section=header&text=Геометрия%20-%20III%20Част&fontSize=48&fontAlignY=37&fontColor=ffffff&animation=fadeIn&desc=Теория%20и%20Практика&descAlignY=55&descSize=16" />
</p>
<div align="center">

  <img src="https://readme-typing-svg.herokuapp.com?font=JetBrains+Mono&size=22&duration=2500&pause=800&color=6A11CB&center=true&vCenter=true&width=600&lines=Хомогенни+Координати+и+Безкрайни+Елементи;Разширени+Евклидови+Пространства;Линейни+%26+Афинни+Трансформации;Tips+And+Tricks;Постановки+и+Решения" />

  <br><br>

  <img src="https://img.shields.io/badge/LaTeX-%D0%97%D0%B0%20%D0%9D%D0%B0%D0%BF%D1%80%D0%B5%D0%B4%D0%BD%D0%B0%D0%BB%D0%B8-blue?style=for-the-badge&logo=latex">  
  <img src="https://img.shields.io/badge/Математика-Увод%20в%20Проективната%20Геометрия-purple?style=for-the-badge">
  <img src="https://img.shields.io/badge/Ниво-Университетско-orange?style=for-the-badge">

</div>

# 📐 Geometry: Нека полудеем заедно
  
### ✍️ Никола Топалов  

---

📘 Материали на български език, структурирани и оформени на LaTeX.

---
## C++17 calculators

The [course notes](geometry-3-study-material/geometry-chapter-3.pdf), [worked problems](geometry-3-problems-and-solutions/problems.md), [summary](geometry-3-summary/geometry-summary-and-tips.md) and [sample exam](Written-Exam/Written-Exam-Example-Problems.pdf) are in Bulgarian. The four [calculators](computation-tools/) have English prompts.

From the repository root, use GNU Make and a C++17 compiler. Only the tests require Python 3.

```sh
make
make check
printf '0 0 1 1  0 0 1 0  2 4 -1 1\n' | build/bin/central-projection-calculator
```

This projects $(2,4,-1)$ from $(0,0,1)$ onto $z=0$. The result `[ 2, 4, 0, 2 ]` represents $(1,2,0)$ after division by the last coordinate. A nonzero vector ending in zero represents a point at infinity. Projection at the center is undefined.

| Executable in `build/bin/` | Input |
| --- | --- |
| `central-projection-calculator` | Center, plane, then point. Use four homogeneous coordinates for each point and four coefficients for the plane. |
| `central-projection-matrix-calculator` | Center and plane only. Prints the 4 × 4 projection matrix. |
| `inverse-matrix-calculator` | Dimension from 1 to 1024, then entries in row order. Uses scaled partial pivoting. |
| `quaternion-multiplication` | Run the built-in example or supply eight command-line arguments in the order `w1 x1 y1 z1 w2 x2 y2 z2`. |

For example, `build/bin/quaternion-multiplication 0 1 0 0 0 0 1 0` computes $ij=k$. Reverse the two groups of four to get $ji=-k$.

## 🎯 Цел

Липсва достъпна онлайн информация по тези теми. Поради тази липса реших да създам този ресурс, за да помогна на студентите да разберат материала по-добре. Целта е да се предоставят ясни обяснения, структурирани записки и полезни примери, които да направят ученето по-лесно и по-достъпно.

## 📚 Съдържание

- 🔹 **Безкрайни елементи и хомогенни координати**
  - Хомогенни координати в равнината 
  - Безкрайни елементи в равнината. Разширена евклидова равнина  
  - Хомогенни координати в пространството
  - Безкрайни елементи в пространството. Разширено евклидово пространство.
  - Линейни трансформации на $𝔼_2^\star$
  - Линейни трансформации на $𝔼_3^\star$. Централно проектиране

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

> Кратко сравнение между $𝔼_2$ и $𝔼_2^\star$:

| Критерий | 𝔼<sub>2</sub> | 𝔼<sub>2</sub><sup>∗</sup> |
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
