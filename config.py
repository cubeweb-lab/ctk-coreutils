#!/usr/bin/env python3
"""
CTK Coreutils Configuration Tool (Tkinter GUI)
"""

import tkinter as tk
from tkinter import ttk, messagebox
import os
import sys


class CTKConfig:
    def __init__(self, root):
        self.root = root
        self.root.title("CTK Coreutils Configuration")
        self.root.geometry("800x600")

        # Variables
        self.variables = {}
        self.utils_vars = {}

        # Load existing config if present
        self.load_config()

        # Create UI
        self.create_widgets()

    def load_config(self):
        """Load .config file if it exists"""
        self.config_data = {}
        if os.path.exists('.config'):
            with open('.config', 'r') as f:
                for line in f:
                    line = line.strip()
                    if line and not line.startswith('#'):
                        if '=' in line:
                            key, value = line.split('=', 1)
                            self.config_data[key] = value

    def get_config_value(self, key, default='n'):
        """Get value from loaded config or return default"""
        return self.config_data.get(key, default)

    def create_widgets(self):
        """Create the configuration UI"""
        # Notebook for tabs
        notebook = ttk.Notebook(self.root)
        notebook.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        # Tab 1: Build Options
        build_frame = ttk.Frame(notebook)
        notebook.add(build_frame, text="Build Options")
        self.create_build_options(build_frame)

        # Tab 2: Utilities
        utils_frame = ttk.Frame(notebook)
        notebook.add(utils_frame, text="Utilities")
        self.create_utilities(utils_frame)

        # Tab 3: Advanced
        adv_frame = ttk.Frame(notebook)
        notebook.add(adv_frame, text="Advanced")
        self.create_advanced(adv_frame)

        # Button frame
        btn_frame = ttk.Frame(self.root)
        btn_frame.pack(fill=tk.X, padx=5, pady=5)

        ttk.Button(btn_frame, text="Save", command=self.save_config).pack(side=tk.RIGHT, padx=5)
        ttk.Button(btn_frame, text="Cancel", command=self.root.quit).pack(side=tk.RIGHT, padx=5)

    def create_build_options(self, parent):
        """Create build options widgets"""
        row = 0

        # BUILD_DIR
        ttk.Label(parent, text="Build directory:").grid(row=row, column=0, sticky=tk.W, padx=5, pady=2)
        self.variables['BUILD_DIR'] = tk.StringVar(value=self.get_config_value('BUILD_DIR', 'build'))
        ttk.Entry(parent, textvariable=self.variables['BUILD_DIR']).grid(row=row, column=1, sticky=tk.EW, padx=5, pady=2)
        row += 1

        # PREFIX
        ttk.Label(parent, text="Installation prefix:").grid(row=row, column=0, sticky=tk.W, padx=5, pady=2)
        self.variables['PREFIX'] = tk.StringVar(value=self.get_config_value('PREFIX', '/usr/local'))
        ttk.Entry(parent, textvariable=self.variables['PREFIX']).grid(row=row, column=1, sticky=tk.EW, padx=5, pady=2)
        row += 1

        # ENABLE_COLOR
        self.variables['ENABLE_COLOR'] = tk.BooleanVar(
            value=self.get_config_value('ENABLE_COLOR', 'y') == 'y'
        )
        ttk.Checkbutton(parent, text="Enable color support",
                       variable=self.variables['ENABLE_COLOR']).grid(row=row, column=0, columnspan=2, sticky=tk.W, padx=5, pady=2)
        row += 1

        # OPTIMIZATION_LEVEL
        ttk.Label(parent, text="Optimization level:").grid(row=row, column=0, sticky=tk.W, padx=5, pady=2)
        self.variables['OPTIMIZATION_LEVEL'] = tk.StringVar(value=self.get_config_value('OPTIMIZATION_LEVEL', '2'))
        opt_combo = ttk.Combobox(parent, textvariable=self.variables['OPTIMIZATION_LEVEL'],
                                values=['0', '1', '2', '3'], state='readonly')
        opt_combo.grid(row=row, column=1, sticky=tk.EW, padx=5, pady=2)
        row += 1

        # DEBUG_MODE
        self.variables['DEBUG_MODE'] = tk.BooleanVar(
            value=self.get_config_value('DEBUG_MODE', 'n') == 'y'
        )
        ttk.Checkbutton(parent, text="Debug mode",
                       variable=self.variables['DEBUG_MODE']).grid(row=row, column=0, columnspan=2, sticky=tk.W, padx=5, pady=2)
        row += 1

        # STATIC_BUILD
        self.variables['STATIC_BUILD'] = tk.BooleanVar(
            value=self.get_config_value('STATIC_BUILD', 'n') == 'y'
        )
        ttk.Checkbutton(parent, text="Static build",
                       variable=self.variables['STATIC_BUILD']).grid(row=row, column=0, columnspan=2, sticky=tk.W, padx=5, pady=2)

        parent.columnconfigure(1, weight=1)

    def create_utilities(self, parent):
        """Create utilities selection widgets"""
        utils = [
            ('UTIL_LS', 'ls - list directory contents'),
            ('UTIL_CAT', 'cat - concatenate files'),
            ('UTIL_CP', 'cp - copy files'),
            ('UTIL_MV', 'mv - move/rename files'),
            ('UTIL_RM', 'rm - remove files'),
            ('UTIL_MKDIR', 'mkdir - create directories'),
            ('UTIL_ECHO', 'echo - display text'),
            ('UTIL_PWD', 'pwd - print working directory'),
            ('UTIL_CHMOD', 'chmod - change file permissions'),
            ('UTIL_LN', 'ln - create links'),
            ('UTIL_HEAD', 'head - output first part of files'),
            ('UTIL_TAIL', 'tail - output last part of files'),
            ('UTIL_WC', 'wc - word/line/byte count'),
            ('UTIL_SORT', 'sort - sort lines'),
            ('UTIL_UNIQ', 'uniq - report/omit repeated lines'),
            ('UTIL_GREP', 'grep - search patterns'),
        ]

        for i, (key, desc) in enumerate(utils):
            var = tk.BooleanVar(value=self.get_config_value(key, 'y') == 'y')
            self.utils_vars[key] = var
            ttk.Checkbutton(parent, text=desc, variable=var).grid(
                row=i, column=0, sticky=tk.W, padx=5, pady=2
            )

    def create_advanced(self, parent):
        """Create advanced options widgets"""
        row = 0

        self.variables['SUPPORT_UTF8'] = tk.BooleanVar(
            value=self.get_config_value('SUPPORT_UTF8', 'y') == 'y'
        )
        ttk.Checkbutton(parent, text="UTF-8 support",
                       variable=self.variables['SUPPORT_UTF8']).grid(row=row, column=0, sticky=tk.W, padx=5, pady=2)
        row += 1

        self.variables['LARGE_FILE_SUPPORT'] = tk.BooleanVar(
            value=self.get_config_value('LARGE_FILE_SUPPORT', 'y') == 'y'
        )
        ttk.Checkbutton(parent, text="Large file support (>2GB)",
                       variable=self.variables['LARGE_FILE_SUPPORT']).grid(row=row, column=0, sticky=tk.W, padx=5, pady=2)
        row += 1

        self.variables['POSIX_STRICT'] = tk.BooleanVar(
            value=self.get_config_value('POSIX_STRICT', 'n') == 'y'
        )
        ttk.Checkbutton(parent, text="Strict POSIX compliance (disable GNU extensions)",
                       variable=self.variables['POSIX_STRICT']).grid(row=row, column=0, sticky=tk.W, padx=5, pady=2)

    def save_config(self):
        """Save configuration to .config file"""
        try:
            with open('.config', 'w') as f:
                f.write("# CTK Coreutils Configuration\n")
                f.write("# Generated by tkconfig\n\n")

                # Build options
                for key, var in self.variables.items():
                    if isinstance(var, tk.BooleanVar):
                        value = 'y' if var.get() else 'n'
                    else:
                        value = var.get()
                    f.write(f"{key}={value}\n")

                f.write("\n# Utilities\n")
                for key, var in self.utils_vars.items():
                    value = 'y' if var.get() else 'n'
                    f.write(f"{key}={value}\n")

            messagebox.showinfo("Success", "Configuration saved to .config")
            self.root.quit()
        except Exception as e:
            messagebox.showerror("Error", f"Failed to save config: {e}")


def main():
    root = tk.Tk()
    app = CTKConfig(root)
    root.mainloop()


if __name__ == '__main__':
    main()
