#include <torch/extension.h>

// x: CPU float32 contiguous tensor
torch::Tensor add_one(torch::Tensor x) {
  TORCH_CHECK(x.device().is_cpu(), "add_one: x must be a CPU tensor");
  TORCH_CHECK(x.dtype() == torch::kFloat32, "add_one: x must be float32");
  // TORCH_CHECK(x.is_contiguous(), "add_one: x must be contiguous");

  auto x_contig = x.contiguous();  // <-- 自动 contiguous
  auto y = torch::empty_like(x_contig);

  const float* x_ptr = x_contig.data_ptr<float>();
  float* y_ptr = y.data_ptr<float>();
  const int64_t n = x_contig.numel();

  for (int64_t i = 0; i < n; ++i) {
    y_ptr[i] = x_ptr[i] + 1.0f;
  }
  return y;
}

PYBIND11_MODULE(TORCH_EXTENSION_NAME, m) {
  m.def("add_one", &add_one, "add_one (CPU, float32)");
}
