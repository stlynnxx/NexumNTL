# Nexum Neurotransmission Language (NTL)


### NexumNTL is a domain-specific memory representation language and compiler written in C for Nexum Intelligentia, a project exploring human-inspired intelligence.

NTL is designed to provide agents with a structured way to represent, encode, exchange and retain associative knowledge. Rather than describing a sequence of instructions for a traditional machine, an NTL document describes memory keys, the concepts associated with them, and references to other memory keys. The compiler translates these records into coordinate-based representations and structured engram data suitable for consumption by an agent.
### Example

```
{'Engine':{'Heads','camshaft','crankshaft','pistons','valves'}};
{'Car':{@Engine,'Transmission','Cab'}};
```
- A memory key identifies the subject of a memory, such as Car.
- An association is an ordinary related morpheme, such as Transmission.
- An associator is a reference to another potential memory key. The @ marker distinguishes it from an ordinary association; @Engine expresses a relationship to the Engine concept.
  
With the default matrix in a fresh session, the compiler produces the following encoded source:
```
{'E14':{'H14','C14','C15','P14','V14'}};
{'C16':{@E14,'T14','C17'}};
```

Engram creation produces structured records with the IDs:

```
S01B01E14H14C14C15P14V14
S01B02C16T14C17@E14
```

The second identifier retains the reference to E14, the same coordinate assigned to Engine. The binary export also contains the original memory keys and association banks, together with metadata and offsets. On the tested Linux x86-64 implementation, this example produces a 349-byte engram export.

### Current status

NexumNTL has reached its initial working implementation. It supports:
- Human-readable .nex source documents and coordinate-based .nexc documents.
- Terminal input to either source format, and .nex file conversion to .nexc.
- Case-sensitive morpheme lookup using paired alphabetic value and encoding matrices.
- Dynamic expansion of the mutable range without displacing immutable seed entries or previously assigned coordinates.
- Loading and explicitly exporting a vocabulary matrix.
- Construction of engram stores and an engram trie from either source format.
- Serialization of engram data into a caller-owned buffer for file output or agent integration.
- Error handling, checked buffer growth and rollback of incomplete vocabulary registrations.
The current implementation is an early-stage compiler and memory representation layer, not a complete cognitive runtime. Associator identities are preserved; automatic expansion of referenced branches, recursive associative traversal and higher-level interpretation are future work.


### Getting started

The reference environment is Linux with a C compiler supporting GNU C11 and POSIX facilities. The development project uses CMake and CLion. Python 3 is useful for inspecting exports.

For a checkout containing the Source/ layout, the [getting-started guide](docs/getting-started.md) includes an independent GCC build of a small standalone demonstration, the Engine/Car input files, and a matching Python export reader. It does not require changes to the existing CMake target.

If the standalone NexumNTL executable is already configured in CLion, rebuild it and run from the repository root so that relative Data/ paths resolve correctly.
File types
Format	Purpose
.nex	Human-readable NTL records; also used for vocabulary-matrix snapshots.
.nexc	NTL records with morphemes replaced by their vocabulary coordinates. The matching matrix must be available for decoding.
.engram	Example extension for the version-1 binary export written by a caller. NTL returns the bytes; the caller chooses the destination and extension.
Documentation
Document	Contents
[Getting started](docs/getting-started.md)	Build, create an engram, inspect the binary output and run common input routes.
[Language reference](docs/language-reference.md)	Syntax, terms, associations, associators, and encoded records.
[Vocabulary matrix](docs/vocabulary-matrix.md)	Immutable and mutable ranges, coordinate assignment, expansion and persistence.
[Runtime API](docs/runtime-api.md)	The run() interface, operation modes, lifecycle and integration.
[Engram export format](docs/engram-export.md)	IDs, in-memory concepts, binary metadata and a native-ABI reader.
[Architecture](docs/architecture.md)	Compiler components, active processing paths and design direction.
[Development and validation](docs/development.md)	Regression tests, current limitations and future development areas.
Project structure
Source/
  Lexer/             Lexical structures and supporting routines
  Parser/            Morpheme lookup, encoding and matrix loading
  SymbolTable/       Shared data structures and vocabulary tables
  SourceGenerator/   Source collection, formatting and file routes
  Compressor/        Record parsing and engram construction
  Usrmor/            User-defined morpheme registration
  main.c             Runtime entry point: run()
  mainhelpers.c      File handling, engram utilities and binary export
  Notes.txt          Development journal (in the supplied source)
Data/                Local input, matrix and export directories
Vocab/               Agent vocabulary files
docs/                Language and implementation documentation
Design direction
NTL is intended to be one component of a broader human-inspired intelligence architecture. Its role is to make associative information explicit, addressable and transferable between agent components, leaving the interpretation of that information to the agent itself.

The focus at this stage is correctness, a stable language representation, and a dependable foundation for continued development.

### Contributing

Contributions are now open; I ask that you please check for any posted Issues before raising any of your own,
unless you've found a security concern that you'd like to bring attention to.

**AI Policy**: Please refrain from submitting 100% AI generated code.
I personally use AI in my daily workflow, in the form of seeking answers to syntax questions, looking over code, debugging, and so forth,
but this project has 100% human designed and written from the start and will continue that tradition on.
There's no need to disclose AI use in your workflow if it's similar to what I've described above.
Whenever further documentation is needed I will accept looser AI standards around that, but I would like at a minimum for the contributor to take an outline and 
say it in their voice, or something along those lines, but the rule remains firm whenever it comes to code. 

### Project Philosophy

NexumNTL is part of a broader effort to investigate alternative approaches to artificial intelligence and computational cognition.
Its development is guided by curiosity, experimentation, and the belief that meaningful progress sometimes requires exploring architectures beyond established conventions.
The project does not assume that human-inspired computational structures will necessarily produce intelligence. Instead, it aims to provide tools and representations through which those ideas can be investigated.

### Relationship to Nexum Intelligentia

Nexum Intelligentia is a broader research initiative exploring human-inspired artificial intelligence, including cognitive units, memory, genetics-inspired representations, and agent interaction.
NexumNTL focuses specifically on the language and memory-representation aspects of that vision.
While the two projects are related, NexumNTL is being developed as a distinct technical component.

More to come on this!

---

**Nexum Intelligentia**

*Rewriting the current tech narrative through superior design and open-hearted machines.*
