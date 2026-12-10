// StaticLib1.cpp : Defines the functions for the static library.
//

#include "pch.h"
#include "framework.h"

#include "DIQKD.hpp"
#include "ErrorCorrection.h"

#include "algorithm.h"
#include "key.h"
#include "mock_classical_session.h"
#include "reconciliation.h"

using namespace Cascade;

#include <vector>
#include <list>
#include <fstream>
#include <string>
#include <cstdlib>
#include <format>
#include <filesystem>

using namespace DIQKD_ns;

void ExperimentWithNoise(uint8_t noise_pct, size_t n_rounds, size_t n_experiments, const std::string& ec_algo)
{
#if 0

	Key correct_key(n_rounds);
	Key noisy_key = correct_key;
	double bit_error_rate = 0.3;
	noisy_key.apply_noise(bit_error_rate);

	auto err_origin = correct_key.compute_bit_error_count(noisy_key);
	size_t n_bits = correct_key.get_nr_bits();
	auto Q = (float)err_origin / n_bits;

	const Algorithm* algorithm = Algorithm::get_by_name(ec_algo);
	MockClassicalSession classical_session(correct_key, algorithm->cache_shuffles);
	Reconciliation reconciliation(*algorithm, classical_session, noisy_key, Q);
	reconciliation.reconcile();
	Key& reconciled_key = reconciliation.get_reconciled_key();

	auto recon_err_count = correct_key.compute_bit_error_count(reconciled_key);

	return;
#endif

	std::string root_dir = "../../data_1e6";

#if 1

	std::ifstream sifting_file;
	int result_count_ = 0;
	sifting_file.open(root_dir + "/sifting/" + std::format("{:03}", noise_pct) + ".csv", std::ios::in);
	std::string line_;
	while (std::getline(sifting_file, line_))
	{
		if (line_.length() > 0)
			result_count_++;

		std::cout << "\t#" << result_count_ << std::endl;

		auto delim_pos = line_.find_first_of(',');
		auto alice_key = line_.substr(0, delim_pos);
		auto bob_key = line_.substr(delim_pos + 1);

		size_t n_bits = alice_key.length();
		Key correct_key(n_bits);
		Key noisy_key(n_bits);

		for (size_t i = 0; i < n_bits; ++i)
		{
			correct_key.set_bit(i, alice_key[i] - '0');
			noisy_key.set_bit(i, bob_key[i] - '0');
		}
		
		auto err_origin = correct_key.compute_bit_error_count(noisy_key);
		auto Q = (float)err_origin / n_bits;
		
		const Algorithm* algorithm = Algorithm::get_by_name(ec_algo);
		MockClassicalSession classical_session(correct_key, algorithm->cache_shuffles);
		Reconciliation reconciliation(*algorithm, classical_session, noisy_key, Q);
		reconciliation.reconcile();
		Key& reconciled_key = reconciliation.get_reconciled_key();

		auto recon_err_count = correct_key.compute_bit_error_count(reconciled_key);

		auto correction_dir = root_dir + "/correction_" + ec_algo;
		if (!std::filesystem::exists(correction_dir))
			std::filesystem::create_directory(correction_dir);

		std::ofstream stats_file;
		stats_file.open(correction_dir + "/" + std::format("{:03}", noise_pct) + ".stats.csv", std::ios::app);

		auto& stats = reconciliation.get_stats();
		stats_file << stats.elapsed_process_time;
		stats_file << "," << stats.elapsed_real_time;
		stats_file << "," << stats.normal_iterations;
		stats_file << "," << stats.biconf_iterations;
		stats_file << "," << stats.start_iteration_messages;
		stats_file << "," << stats.start_iteration_bits;
		stats_file << "," << stats.ask_parity_messages;
		stats_file << "," << stats.ask_parity_blocks;
		stats_file << "," << stats.ask_parity_bits;
		stats_file << "," << stats.reply_parity_bits;
		stats_file << "," << stats.reconciliation_bits;
		stats_file << "," << stats.efficiency;
		stats_file << "," << stats.reconciliation_bits_per_key_bit;
		stats_file << "," << stats.infer_parity_blocks;
		stats_file << "," << reconciliation.get_start_iteration_block_size();

		stats_file << std::endl;
		stats_file.close();

		std::ofstream correction_file;
		correction_file.open(correction_dir + "/" + std::format("{:03}", noise_pct) + ".csv", std::ios::app);
		correction_file << n_bits;
		
		for (auto& iter_key : reconciliation.get_iter_keys())
		{
			auto iter_err_count = correct_key.compute_bit_error_count(iter_key);
			correction_file << "," << iter_err_count;
			continue;
		}

		correction_file << std::endl;
		correction_file.close();

		continue;
	}
	sifting_file.close();

	return;
#endif

	std::stringstream file_name;
	file_name << root_dir + "/readout/";
	file_name << std::format("{:03}", noise_pct);
	file_name << ".csv";

	std::ifstream csv_file;
	int result_count = 0;
	csv_file.open(file_name.str(), std::ios::in);
	std::string line;
	while (std::getline(csv_file, line))
	{
		if (line.length() > 0)
			result_count++;
	}
	csv_file.close();

	//std::ofstream result_file;
	//result_file.open(file_name.str(), std::ios::app);

	for (int experiment_id = result_count; experiment_id < n_experiments; experiment_id++)
	{
		bool success = false;

		do
		{
			try
			{
				DIQKD protocol(n_rounds, noise_pct, root_dir, ec_algo);
				protocol.Work();

				/*auto result*/ 
				/*auto CHSH = std::get<0>(result);
				auto QBER = std::get<1>(result);*/

				/*result_file << noise_100_id << "," << CHSH << "," << QBER;

				result_file << "," << protocol.GetInputBinary(PEER_TYPE_ALICE);
				result_file << "," << protocol.GetInputBinary(PEER_TYPE_BOB);
				result_file << "," << protocol.GetOutputBinary(PEER_TYPE_ALICE);
				result_file << "," << protocol.GetOutputBinary(PEER_TYPE_BOB);

				result_file << std::endl;*/

				success = true;
			}
			catch (...)
			{
			}

		} while (!success);

		continue;
	}

	//result_file.close();

	return;
}
