#include "shell.h"
#include "common.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const char *display_shell() {
  char *shell = (char *)malloc(64 * sizeof(char));
  if (shell == NULL) {
    return NULL;
  }

  const char *ver = NULL;
  const char *name = run_command_s("echo ${SHELL##*/}");

  if (strncmp(name, "bash", strlen("bash")) == 0) {
    ver = run_command_s("echo $BASH_VERSION");
  } else if (strncmp(name, "ksh", strlen("ksh")) == 0) {
    ver = run_command_s("echo $KSH_VERSION | sed 's/^.*v//' | sed 's/ .*$//'");
  } else if (strncmp(name, "zsh", strlen("zsh")) == 0) {
    ver = run_command_s("zsh --version | sed 's/ (.*$//' | sed 's/zsh //'");
  } else if (strncmp(name, "yash", strlen("yash")) == 0) {
    ver = run_command_s("LC_ALL=C yash --version | head -1 | "
        "sed 's/Yet another shell, version //'");
  } else if (strncmp(name, "tsch", strlen("tsch")) == 0) {
    ver = run_command_s("tcsh --version | sed 's/tcsh //' | sed 's/ .*$//'");
  } else if (strncmp(name, "csh", strlen("csh")) == 0) {
    ver = run_command_s("csh --version | head -1 | sed 's/csh //' | sed 's/ .*$//'");
  } else if (strncmp(name, "fish", strlen("fish")) == 0) {
    ver = run_command_s("fish --version | sed 's/fish, version //'");
  } else if (strncmp(name, "dash", strlen("dash")) == 0) {
    ver = run_command_s("dash -c 'echo $DASH_VERSION'");
  } else if (strncmp(name, "ash", strlen("ash")) == 0) {
    ver = run_command_s("ash --version | head -1 | sed 's/.*ash //' | sed 's/ .*$//'");
  } else if (strncmp(name, "mksh", strlen("mksh")) == 0) {
    ver = run_command_s("mksh -c 'echo $KSH_VERSION' | sed 's/.*MIRBSD KSH //' | sed 's/ .*$//'");
  } else if (strncmp(name, "sh", strlen("sh")) == 0) {
    ver = run_command_s("sh --version | head -1");
  } else {
    ver = NULL;
  }

  if (ver != NULL) {
    snprintf(shell, 64, "%s %s", name, ver);
  } else {
    snprintf(shell, 64, "%s", name);
  }

  free((void *)name);
  if (ver != NULL) free((void *)ver);

  return shell;
}
