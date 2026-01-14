#include <string>
#include <stdio.h>
#include <vector>
#include <chrono>

using namespace std;

class Block
{
private:
    long index;
    string timestamp;
    string data;
    string prevHash;
    string hash;

    void calculateHash()
    {
        this->hash = to_string(this->index) + this->timestamp + this->data + this->prevHash;
    }

public:
    Block(long index, string timestamp, string data, string prevHash)
    {
        this->index = index;
        this->timestamp = timestamp;
        this->data = data;
        this->prevHash = prevHash;
        this->calculateHash();
    }

    long getIndex() const
    {
        return this->index;
    }

    string getHash() const
    {
        return this->hash;
    }

    string getPrevHash() const
    {
        return this->prevHash;
    }

    bool isValid()
    {
        string currentHash = this->hash;
        string recalculatedHash = to_string(this->index) + this->timestamp + this->data + this->prevHash;
        return currentHash == recalculatedHash;
    }
};

class Blockchain
{
private:
    vector<Block> chain;

public:
    Blockchain()
    {
        Block genesisBlock(0, to_string(chrono::system_clock::to_time_t(chrono::system_clock::now())), "Genesis Block", "0");
        chain.push_back(genesisBlock);
    }

    const vector<Block> &getChain()
    {
        return chain;
    }

    void addBlock(string data)
    {
        Block lastBlock = chain.back();

        long newIndex = lastBlock.getIndex() + 1;
        string timestamp = to_string(chrono::system_clock::to_time_t(chrono::system_clock::now()));
        string prevHash = lastBlock.getHash();

        Block newBlock(newIndex, timestamp, data, prevHash);
        chain.push_back(newBlock);
    }

    bool isChainValid(const vector<Block> &chainToValidate)
    {
        for (size_t i = 1; i < chainToValidate.size(); i++)
        {
            Block currentBlock = chainToValidate[i];
            Block previousBlock = chainToValidate[i - 1];

            if (!currentBlock.isValid())
            {
                return false;
            }

            if (currentBlock.getPrevHash() != previousBlock.getHash())
            {
                return false;
            }

            if (currentBlock.getIndex() != previousBlock.getIndex() + 1)
            {
                return false;
            }
        }
        return true;
    }

    void replaceChain(vector<Block> newChain)
    {
        if (newChain.size() > chain.size() && isChainValid(newChain))
        {
            chain = newChain;
        }
    }
};

int main()
{
    Blockchain blockchain;
    blockchain.addBlock("Sending 1 BTC to Alice");
    blockchain.addBlock("Sending 2 BTC to Bob");

    if (blockchain.isChainValid(blockchain.getChain()))
    {
        printf("Blockchain is valid.\n");
    }
    else
    {
        printf("Blockchain is invalid.\n");
    }

    return 0;
}