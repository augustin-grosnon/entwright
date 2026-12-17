# Roadmap

## Features

| Area | Feature | Status |
| --- | --- | --- |
| Entities | Ids with a generation, stale handles detected | Done |
| Entities | Chained immediate edits with `EntityRef` | Done |
| Entities | Chained edits recorded as commands, usable in systems | Planned |
| Entities | Components built in place from constructor arguments | Planned |
| Queries | Required, optional and excluded components | Done |
| Queries | Filters on layer, scene and parent | Done |
| Queries | Entity in the results with `includeEntity` | Done |
| Queries | Support for `std::ranges` | Done |
| Systems | Phases, ordering, pause and resume | Done |
| Systems | Component lookup on any entity with `tryGet` | Done |
| Systems | Systems built in place from constructor arguments | Planned |
| Scripting | Scripts that receive an entity and its components, run by a wrapper system | Idea |
| World | Commands, resources, events, assets, scenes, layers, relationships | Done |

## Engine work

| Area | Change | Reason | Status |
| --- | --- | --- | --- |
| Errors | Report errors in release builds instead of relying on `assert` | Misuse is undefined behavior once asserts are off | Planned |
| Storage | Remove the untyped `getRaw` access | Type safety | Planned |
| Storage | Rename `Storage` to `ComponentStorage`, with its registry and interface | It only holds components | Planned |
| Resources | Merge the two `add` overloads | Possible overload ambiguity | Planned |
| World | Group and sort methods the same way in the header and the source | Readability | Planned |
| World | Make `commit` private | Only public for the tests | Planned |
| World | Move pass-through methods to the managers they call | `World` is too large | Planned |

## Open questions

| Question | Context |
| --- | --- |
| Use sub-namespaces such as `ecs::entities`? | Everything is in `ECS` |
| Can systems use commands without including `CommandBuffer.hpp`? | `World` only forward-declares it |
| Remove `deltaTime` from `SystemContext`? | A `Time` resource could hold it |
| Rename immediate methods of `World`? | `add` and `destroy` do not say that they skip the command buffer |
