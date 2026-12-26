# Third-party notices

LeDigit is released under the MIT licence (see [LICENSE](LICENSE)). It uses or
bundles the following third-party components. Their licences apply in addition
to the LeDigit licence.

---

## AMY synthesiser

- **Project:** AMY (<https://github.com/shorepine/amy>)
- **Use in LeDigit:** vendored source under `third_party/amy/src`, compiled as
  the static library `LeDigitAmy`. AMY is used unmodified.
- **Licence:** MIT

```text
MIT License

Copyright (c) 2022 Brian Whitman and Daniel PW Ellis

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

The original notice is also kept at `third_party/amy/LICENSE`.

---

## JUCE framework

- **Project:** JUCE (<https://juce.com>), version 9.0.7
- **Use in LeDigit:** build dependency. CMake uses a local JUCE checkout when
  `JUCE_DIR` is set or `~/JUCE` (or `%USERPROFILE%\JUCE` on Windows) exists,
  otherwise it downloads JUCE 9.0.7 with CMake `FetchContent`. JUCE is not
  copied into this repository.
- **Licence:** The JUCE Framework modules are dual-licensed under the
  **GNU Affero General Public License v3 (AGPLv3)** and the commercial
  **JUCE 9 licence**. By building, downloading, installing, or using JUCE you
  choose one of those licences and must comply with its terms.

  - AGPLv3: <https://www.gnu.org/licenses/agpl-3.0.en.html>
  - Commercial JUCE 9 licence and end-user licence agreement:
    <https://juce.com/legal/juce-9-licence/>
  - JUCE licence overview and FAQ: <https://juce.com/get-juce/#licensing-faq>

  JUCE is provided "as is" without warranty. Review the JUCE licence terms and
  choose the option that fits how you distribute LeDigit. A build distributed
  under the AGPLv3 must comply with the AGPLv3, including making the complete
  corresponding source code available under that licence. A closed-source or
  commercial distribution needs an appropriate licence from JUCE.

---

## Barlow fonts

- **Project:** Barlow and Barlow Condensed
  (<https://github.com/jpt/barlow>)
- **Use in LeDigit:** the Regular, Medium, and SemiBold Condensed typefaces are
  embedded through JUCE's `juce_add_binary_data` (`Assets/fonts/`).
- **Licence:** SIL Open Font License, Version 1.1. The full licence text is in
  [`Assets/fonts/OFL.txt`](Assets/fonts/OFL.txt).

```text
Copyright 2017 The Barlow Project Authors (https://github.com/jpt/barlow)

This Font Software is licensed under the SIL Open Font License, Version 1.1.
```

---

## oncTom marks

The LeDigit name, the LeDigit panel artwork and layout, and the oncTom logo
and wordmark are the work of oncTom. All 32 built-in programs and all 8
algorithm definitions in `Source/Presets.cpp` are original designs created for
LeDigit.
