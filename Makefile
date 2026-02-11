.PHONY: build dev clean test

build:
	python setup.py build_ext --inplace

dev:
	bear -- python setup.py build_ext --inplace

test:
	python -c "import torch, myop_ext; x=torch.tensor([1.0,2.0], dtype=torch.float32); print(myop_ext.add_one(x))"

clean:
	rm -rf build *.so *.pyd *.dll *.dylib compile_commands.json
