# Dependency licenses

CMake fetches these upstream projects at immutable commits. Their code is not vendored in this repository; build directories are excluded from Git.

| Dependency | Revision | License |
|---|---|---|
| [CLI11](https://github.com/CLIUtils/CLI11/blob/v2.6.2/LICENSE) | `37bb6edc5317e99af72ef48405e65d9ca5218861` (v2.6.2) | BSD 3-Clause |
| [cpp-peglib](https://github.com/yhirose/cpp-peglib/blob/v1.15.1/LICENSE) | `206fc7b2345d19c99b2bd2c8d443f1db2b3b2e00` (v1.15.1) | MIT |
| [Glaze](https://github.com/stephenberry/glaze/blob/v7.9.1/LICENSE) | `cadcadea26554cc4214769e358f981426e40a02a` (v7.9.1) | MIT, with an optional compiled-form exception described in its README |
| [pugixml](https://github.com/zeux/pugixml/blob/v1.16/LICENSE.md) | `c8033ce9d039e7f9d134877c363397b3cfe20816` (v1.16) | MIT |

The pinned source trees' license files were checked locally. Source redistribution must retain the applicable copyright and permission notices; binary redistribution must include the notices required by each dependency, particularly CLI11's BSD 3-Clause notice. This repository currently contains no prebuilt binaries.
