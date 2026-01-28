/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

// clang-format off
//#include <cstddef>

// Default constraint for the probe arguments as operands.
#ifndef MW_SDT_ARG_CONSTRAINT
#define MW_SDT_ARG_CONSTRAINT      "nor"
#endif

// Instruction to emit for the probe.
#if defined(__x86_64__) || defined(__i386__)
#define MW_SDT_NOP                 nop
#elif defined(__aarch64__) || defined(__arm__)
#define MW_SDT_NOP                 nop
#else
#error "Unsupported architecture"
#endif

// Note section properties.
#define MW_SDT_NOTE_NAME           "stapsdt"
#define MW_SDT_NOTE_TYPE           3

// Semaphore variables are put in this section
#define MW_SDT_SEMAPHORE_SECTION   ".probes"

// Size of address depending on platform.
#ifdef __LP64__
#define MW_SDT_ASM_ADDR            .8byte
#else
#define MW_SDT_ASM_ADDR            .4byte
#endif

// Assembler helper Macros.
#define MW_SDT_S(x)                #x

#define MW_SDT_ASM_1(x)                      \
  MW_SDT_S(x) "\n"
#define MW_SDT_ASM_2(a, b)                   \
  MW_SDT_S(a) "," MW_SDT_S(b) "\n"
#define MW_SDT_ASM_3(a, b, c)                \
  MW_SDT_S(a) "," MW_SDT_S(b) ","         \
  MW_SDT_S(c) "\n"
#define MW_SDT_ASM_4(a, b, c, d)             \
  MW_SDT_S(a) "," MW_SDT_S(b) ","         \
  MW_SDT_S(c) "," MW_SDT_S(d) "\n"
#define MW_SDT_ASM_5(a, b, c, d, e)          \
  MW_SDT_S(a) "," MW_SDT_S(b) ","         \
  MW_SDT_S(c) "," MW_SDT_S(d) ","         \
  MW_SDT_S(e) "\n"

#define MW_SDT_ASM_STRING(x)       MW_SDT_ASM_1(.asciz MW_SDT_S(x))

// Helper to determine the size of an argument.
#define MW_SDT_IS_ARRAY_POINTER(x)  ((__builtin_classify_type(x) == 14) ||  \
                                        (__builtin_classify_type(x) == 5))
#define MW_SDT_ARGSIZE(x)  (MW_SDT_IS_ARRAY_POINTER(x)                   \
                               ? sizeof(void*)                                 \
                               : sizeof(x))

// Format of each probe arguments as operand.
// Size of the argument tagged with MW_SDT_Sn, with "n" constraint.
// Value of the argument tagged with MW_SDT_An, with configured constraint.
#define MW_SDT_ARG(n, x)                                                    \
  [MW_SDT_S##n] "n"                ((size_t)MW_SDT_ARGSIZE(x)),          \
  [MW_SDT_A##n] MW_SDT_ARG_CONSTRAINT (x)

// Templates to append arguments as operands.
#define MW_SDT_OPERANDS_0()        [__sdt_dummy] "g" (0)
#define MW_SDT_OPERANDS_1(_1)      MW_SDT_ARG(1, _1)
#define MW_SDT_OPERANDS_2(_1, _2)                                           \
  MW_SDT_OPERANDS_1(_1), MW_SDT_ARG(2, _2)
#define MW_SDT_OPERANDS_3(_1, _2, _3)                                       \
  MW_SDT_OPERANDS_2(_1, _2), MW_SDT_ARG(3, _3)
#define MW_SDT_OPERANDS_4(_1, _2, _3, _4)                                   \
  MW_SDT_OPERANDS_3(_1, _2, _3), MW_SDT_ARG(4, _4)
#define MW_SDT_OPERANDS_5(_1, _2, _3, _4, _5)                               \
  MW_SDT_OPERANDS_4(_1, _2, _3, _4), MW_SDT_ARG(5, _5)
#define MW_SDT_OPERANDS_6(_1, _2, _3, _4, _5, _6)                           \
  MW_SDT_OPERANDS_5(_1, _2, _3, _4, _5), MW_SDT_ARG(6, _6)
#define MW_SDT_OPERANDS_7(_1, _2, _3, _4, _5, _6, _7)                       \
  MW_SDT_OPERANDS_6(_1, _2, _3, _4, _5, _6), MW_SDT_ARG(7, _7)
#define MW_SDT_OPERANDS_8(_1, _2, _3, _4, _5, _6, _7, _8)                   \
  MW_SDT_OPERANDS_7(_1, _2, _3, _4, _5, _6, _7), MW_SDT_ARG(8, _8)
#define MW_SDT_OPERANDS_9(_1, _2, _3, _4, _5, _6, _7, _8, _9)               \
  MW_SDT_OPERANDS_8(_1, _2, _3, _4, _5, _6, _7, _8), MW_SDT_ARG(9, _9)

// Templates to reference the arguments from operands in note section.
#define MW_SDT_ARGFMT(no)        %n[MW_SDT_S##no]@%[MW_SDT_A##no]
#define MW_SDT_ARG_TEMPLATE_0    /*No arguments*/
#define MW_SDT_ARG_TEMPLATE_1    MW_SDT_ARGFMT(1)
#define MW_SDT_ARG_TEMPLATE_2    MW_SDT_ARG_TEMPLATE_1 MW_SDT_ARGFMT(2)
#define MW_SDT_ARG_TEMPLATE_3    MW_SDT_ARG_TEMPLATE_2 MW_SDT_ARGFMT(3)
#define MW_SDT_ARG_TEMPLATE_4    MW_SDT_ARG_TEMPLATE_3 MW_SDT_ARGFMT(4)
#define MW_SDT_ARG_TEMPLATE_5    MW_SDT_ARG_TEMPLATE_4 MW_SDT_ARGFMT(5)
#define MW_SDT_ARG_TEMPLATE_6    MW_SDT_ARG_TEMPLATE_5 MW_SDT_ARGFMT(6)
#define MW_SDT_ARG_TEMPLATE_7    MW_SDT_ARG_TEMPLATE_6 MW_SDT_ARGFMT(7)
#define MW_SDT_ARG_TEMPLATE_8    MW_SDT_ARG_TEMPLATE_7 MW_SDT_ARGFMT(8)
#define MW_SDT_ARG_TEMPLATE_9    MW_SDT_ARG_TEMPLATE_8 MW_SDT_ARGFMT(9)

// Semaphore define, declare and probe note format

#define MW_SDT_SEMAPHORE(provider, name)                                    \
  mw_sdt_semaphore_##provider##_##name

#define MW_SDT_DEFINE_SEMAPHORE(provider, name)                             \
  extern "C" {                                                                 \
    MW_NAME_RESOLVABLE volatile unsigned short                              \
      MW_SDT_SEMAPHORE(provider, name)                                      \
      __attribute__((section(MW_SDT_SEMAPHORE_SECTION), used)) = 0;         \
  }

#define MW_SDT_DECLARE_SEMAPHORE(provider, name)                            \
  extern "C" MW_NAME_RESOLVABLE volatile unsigned short                     \
    MW_SDT_SEMAPHORE(provider, name)

#define MW_SDT_SEMAPHORE_NOTE_0(provider, name)                             \
  MW_SDT_ASM_1(     MW_SDT_ASM_ADDR 0) /*No Semaphore*/                  \

#define MW_SDT_SEMAPHORE_NOTE_1(provider, name)                             \
  MW_SDT_ASM_1(MW_SDT_ASM_ADDR MW_SDT_SEMAPHORE(provider, name))

#define MW_SDT_SEMAPHORE_OPERAND_0(provider, name)                          \
  [__sdt_semaphore] "ip" (0) /*No Semaphore*/

#define MW_SDT_SEMAPHORE_OPERAND_1(provider, name)                          \
  [__sdt_semaphore] "ip" (&MW_SDT_SEMAPHORE(provider, name))

// Structure of note section for the probe.
#define MW_SDT_NOTE_CONTENT(provider, name, has_semaphore, arg_template)    \
  MW_SDT_ASM_1(990: MW_SDT_NOP)                                          \
  MW_SDT_ASM_3(     .pushsection .note.stapsdt,"?","note")                  \
  MW_SDT_ASM_1(     .balign 4)                                              \
  MW_SDT_ASM_3(     .4byte 992f-991f, 994f-993f, MW_SDT_NOTE_TYPE)       \
  MW_SDT_ASM_1(991: .asciz MW_SDT_NOTE_NAME)                             \
  MW_SDT_ASM_1(992: .balign 4)                                              \
  MW_SDT_ASM_1(993: MW_SDT_ASM_ADDR 990b)                                \
  MW_SDT_ASM_1(     MW_SDT_ASM_ADDR _.stapsdt.base)                      \
  MW_SDT_SEMAPHORE_NOTE_##has_semaphore(provider, name)                     \
  MW_SDT_ASM_STRING(provider)                                               \
  MW_SDT_ASM_STRING(name)                                                   \
  MW_SDT_ASM_STRING(arg_template)                                           \
  MW_SDT_ASM_1(994: .balign 4)                                              \
  MW_SDT_ASM_1(     .popsection)

// Structure of base section for the probe.
#define MW_SDT_BASE_CONTENT                                                 \
  MW_SDT_ASM_1(     .ifndef _.stapsdt.base)                                 \
  MW_SDT_ASM_5(     .pushsection .stapsdt.base, "aG", "progbits",           \
                       .stapsdt.base,comdat)                                   \
  MW_SDT_ASM_1(     .weak _.stapsdt.base)                                   \
  MW_SDT_ASM_1(     .hidden _.stapsdt.base)                                 \
  MW_SDT_ASM_1(     _.stapsdt.base: .space 1)                               \
  MW_SDT_ASM_2(     .size _.stapsdt.base, 1)                                \
  MW_SDT_ASM_1(     .popsection)                                            \
  MW_SDT_ASM_1(     .endif)

// Main probe Macro.
// NOLINTBEGIN(cppcoreguidelines-avoid-do-while)
#define MW_SDT_PROBE(provider, name, has_semaphore, n, arglist)             \
  do {                                                                         \
    __asm__ __volatile__ (                                                     \
      MW_SDT_NOTE_CONTENT(                                                  \
        provider, name, has_semaphore, MW_SDT_ARG_TEMPLATE_##n)             \
      :: MW_SDT_SEMAPHORE_OPERAND_##has_semaphore(provider, name),          \
         MW_SDT_OPERANDS_##n arglist                                        \
    );                                                                         \
    __asm__ __volatile__ (                                                     \
      MW_SDT_BASE_CONTENT                                                   \
    );                                                                         \
  } while (0)
// NOLINTEND(cppcoreguidelines-avoid-do-while)

// Helper Macros to handle variadic arguments.
#define MW_SDT_NARG_(_0, _1, _2, _3, _4, _5, _6, _7, _8, _9, N, ...) N
#define MW_SDT_NARG(...)                                                    \
  MW_SDT_NARG_(__VA_ARGS__, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0)
#define MW_SDT_PROBE_N(provider, name, has_semaphore, N, ...)               \
  MW_SDT_PROBE(provider, name, has_semaphore, N, (__VA_ARGS__))
