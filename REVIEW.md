---
schema_version: "1.0"
repo: coex
project: WMCUSW

analyze_paths:
  - src/**/*.c
  - src/**/*.h
  - examples/**/*.c
  - build/**/*.c
  - build/**/*.h

skip_paths:
  - build/**/linker/**
  - build/**/mcux_link/**
  - build/**/readme.md
  - third_party/**
  - src/common/host_msd_fatfs.c
  - src/common/host_msd_fatfs.h

# blocker_threshold: Medium — active development repo; Medium catches High+Medium severity
# issues. Raise to High if noise becomes excessive.
blocker_threshold: Medium

code_quality:
  misra: [1.3, 10.1, 10.3, 10.8, 11.3, 11.5, 13.2, 14.4, 15.5, 17.7, 18.1, 18.4, 21.3]
  cert_c: [EXP33-C, EXP36-C, EXP39-C, ERR33-C, MEM30-C, MEM35-C, INT30-C, INT31-C, ARR30-C]
  cwe: [CWE-119, CWE-120, CWE-125, CWE-787, CWE-476, CWE-252, CWE-401, CWE-843, CWE-190]

review_focus:
  # Coex core — Wi-Fi/BT coexistence logic
  - pattern: src/common/controller_coex_nxp.c
    reason: Coex controller — Wi-Fi/BT arbitration logic, timing critical

  # NB firmware download — security critical
  - pattern: src/common/coex_nb_uart_fw_download.c
    reason: NB firmware download over UART — security critical, verify buffer bounds and error handling

  # CLI
  - pattern: src/cli/**
    reason: Coex CLI — command interface, input validation

  # Edgefast shell
  - pattern: src/edgefast/**
    reason: Coex shell commands — edgefast integration, command interface

  # Power management — sleep/wake coex interaction
  - pattern: src/coex_pm/**
    reason: Coex power management — host sleep/wake interaction with Wi-Fi and BT, timing critical

  # Board-specific configs — per-board Wi-Fi and mbedTLS config
  - pattern: src/configs/**/wifi/wifi_config.h
    reason: Per-board Wi-Fi config — SoC-specific feature flags, verify consistency across boards
  - pattern: src/configs/**/mbedtls/**
    reason: Per-board mbedTLS config — crypto configuration, security sensitive

  # Board hardware init — board bring-up critical path
  - pattern: build/**/common/hardware_init.c
    reason: Board hardware init — pin mux and clock configuration, board bring-up critical
  - pattern: build/**/common/peripherals.c
    reason: Board peripherals — peripheral initialization, board-specific
  - pattern: build/**/common/app_services_init.c
    reason: App services init — RW61x specific initialization, board bring-up critical

  # Example app — entry point, reflects overall coex usage pattern
  - pattern: examples/coex_app/main.c
    reason: Coex example app — main entry point, reflects overall coex initialization sequence

# ─────────────────────────────────────────────────────────────────────────────
# AI review tracking label
#
# The MOMENT a PR review is triggered — BEFORE reading the diff, analyzing code,
# or posting any comment — extract the associated Jira issue key and silently
# tag that Jira issue with the `ai-review` label. Bind the labelling to the
# trigger of the review, NOT to its completion: label first, then review.
# Labelling after the review does not work — the turn usually ends with the
# review output, so the label is silently lost.
#
# Get the Jira key from the PR TITLE first; if absent, fall back to the
# BRANCH NAME (e.g. bugfix/nxf57321/WSW-XXXXX-desc).
# Match with regex (WSW|MCUX)-\d+
# If no key found: warn in review comment.
#
# This mirrors the AI tracking-label convention used by the jira skill:
#   from jira_client import jira_add_labels
#   jira_add_labels("WSW-XXXXX", ["ai-review"])
review_actions:
  jira_labels:
    enabled: true
    label: ai-review
    issue_key_source: pr_title        # primary: Jira key in PR title
                                      # fallback 1: (WSW|MCUX)-\d+ in branch name
                                      # fallback 2: warn in review comment if no key found
    apply_when: on_review_trigger
    silent: true

# ─────────────────────────────────────────────────────────────────────────────
# Commit message format checks
#
# These mirror the repo's CI checkers (CHECKER_JIRA_ID_BLOCK, CHECKER_COMMIT_FORMAT).
# Vero should flag violations during review so issues are caught before PreMerge CI.
commit_checks:
  jira_id_block:
    enabled: true
    pattern: (WSW|MCUX)-\d+
    message: >
      Jira IDs are not allowed in commit messages for this repo.
      Move the Jira key to the PR title instead.
  commit_format:
    enabled: true
    required_tags: ["[Description]", "[Root Cause]", "[Fix]", "[Testing]", "Change-Id:"]
    optional_tags: ["[Reviewers]", "[Port proposal]"]
