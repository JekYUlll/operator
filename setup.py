from setuptools import setup
from torch.utils.cpp_extension import CppExtension, BuildExtension

setup(
    name="myop_ext",
    ext_modules=[
        CppExtension(
            name="myop_ext",
            sources=["myop.cpp"],
            extra_compile_args=["-O2"],
        )
    ],
    cmdclass={"build_ext": BuildExtension},
)
